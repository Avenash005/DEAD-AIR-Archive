#include "Broadcast.h"
#include "AudioMixerBlueprintLibrary.h"
#include "Misc/FileHelper.h"
#include "Components/LightComponent.h"
#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DynamicRHI.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UnrealClient.h"
#include "InputKeyEventArgs.h"
#include "Engine/LocalPlayer.h"

void ABroadcastDirector::Check(bool Good, const FString& What)
{
    if (!Good) ++Errors;
    UE_LOG(LogTemp,Display,TEXT("DEADAIR %s %s"),Good?TEXT("PASS"):TEXT("FAIL"),*What);
}

void ABroadcastDirector::Aim(FName Id,FVector Position,float Height)
{
    auto* PC=GetWorld()->GetFirstPlayerController();
    auto* Pawn=CastChecked<ACharacter>(PC->GetPawn());
    Pawn->GetCharacterMovement()->StopMovementImmediately();
    Pawn->SetActorLocation(Position,false,nullptr,ETeleportType::TeleportPhysics);
    FVector AimPoint=Objects.FindChecked(Id)->GetActorLocation();
    AimPoint.Z=Height;
    PC->SetControlRotation((AimPoint-Position-FVector(0,0,75)).Rotation());
}

void ABroadcastDirector::Capture(const FString& Name)
{
    if (RunMode=="Route") return;
    FString Path=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Phase1C1/Shots")/(Name+TEXT(".png")));
    FScreenshotRequest::RequestScreenshot(Path,false,false,false);
}

void ABroadcastDirector::Test(float Dt)
{
#if !UE_BUILD_SHIPPING
    auto* PC=GetWorld()->GetFirstPlayerController();
    APawn* Pawn=PC->GetPawn();
    if (!PC->GetLocalPlayer() || !PC->GetLocalPlayer()->ViewportClient) return;
    FString Mode;
    FParse::Value(FCommandLine::Get(),TEXT("AirMode="),Mode);
    auto End=[this]()
    {
        if (RouteTimes.Num())
        {
            double Total=0;
            for (double Time:RouteTimes) Total+=Time;
            RouteTimes.Sort();
            int N=RouteTimes.Num();
            UE_LOG(LogTemp,Display,TEXT("DEADAIR ROUTE frames=%d seconds=%.3f fps=%.2f p95Ms=%.3f p99Ms=%.3f maxMs=%.3f flashFrames=%d flashMaxMs=%.3f changeMaxMs=%.3f"),
                N,Total/1000,N*1000/Total,RouteTimes[N*95/100],RouteTimes[N*99/100],RouteTimes.Last(),FlashFrames,FlashMax,ChangeMax);
        }
        UE_LOG(LogTemp,Display,TEXT("DEADAIR END errors=%d stage=%d"),Errors,State->Stage);
        FPlatformMisc::RequestExit(false);
        bTest=false;
    };
    const FVector TvSpot(339,118,90),Table(386,298,90),KitchenSpot(818,429,90),Panel(870,267,90);
    auto UseAt=[&](FName Id)
    {
        Check(Focus && Focus->Role==Id,FString::Printf(TEXT("trace %s (hit %s)"),*Id.ToString(),Focus?*Focus->Role.ToString():TEXT("none")));
        Input(EKeys::E);
    };
    if (Wait>0 && Mode!="Route") { Wait-=Dt; return; }
    if (Mode=="Before" && TestStep==0)
    {
        static int Frame=0;
        if (Frame++<40)
        {
            PC->InputKey(FInputKeyEventArgs(PC->GetLocalPlayer()->ViewportClient->Viewport,
                INPUTDEVICEID_NONE,EKeys::MouseX,10.f,Dt,1,FPlatformTime::Cycles64()));
            return;
        }
        if (Frame<55) return;
        UE_LOG(LogTemp,Display,TEXT("DEADAIR LEGACY yaw after 400 counts=%.4f"),PC->GetControlRotation().Yaw);
    }
    if (Mode=="Before" || Mode=="Views")
    {
        struct Pose { double X,Y,Pitch,Yaw; };
        static const Pose Views[]={{93,249,-5,0},{251,101,-3,-96},{898,249,-4,0},{723,561,-5,98},{650,32,-16,-30},{700,-86,-2,-90},{163,264,-9,51}};
        const int I=TestStep/2;
        if (I>=UE_ARRAY_COUNT(Views)) { End(); return; }
        auto V=Views[I];
        if (TestStep++%2==0)
        {
            Pawn->SetActorLocation(FVector(V.X,V.Y,90),false,nullptr,ETeleportType::TeleportPhysics);
            PC->SetControlRotation(FRotator(V.Pitch,V.Yaw,0));
            Wait=I==0?3:1;
        }
        else
        {
            Capture(FString::Printf(TEXT("%s-%d"),*Mode,I));
            Wait=.24f;
        }
        return;
    }
    if (Mode=="Route" && (TestStep>1 || LastFrame>0))
    {
        double Now=FPlatformTime::Seconds();
        if (LastFrame>0)
        {
            double Ms=(Now-LastFrame)*1000;
            RouteTimes.Add(Ms);
            if (Flash>0) {++FlashFrames; FlashMax=FMath::Max(FlashMax,Ms);}
            if (Now<TransitionUntil) ChangeMax=FMath::Max(ChangeMax,Ms);
        }
        LastFrame=Now;
    }
    if (Wait>0) { Wait-=Dt; return; }
    if (Mode=="Test" && TestStep==0 && Title)
    {
        static int Frame=0;
        if (Frame==60) Capture("Title");
        if (Frame==73) MenuInput(EKeys::Escape);
        if (Frame==75)
        {
            Check(Menu && UGameplayStatics::IsGamePaused(this),TEXT("settings pause"));
            MenuInput(EKeys::Right);
            Capture("Pause");
        }
        if (Frame==81)
        {
            MenuInput(EKeys::Enter);
            Check(!Menu && Settings->Sensitivity==11,TEXT("live adjustment"));
            Settings->Sensitivity=10;
            MenuInput(EKeys::Enter);
        }
        ++Frame;
        return;
    }
    if (Mode=="Test" && TestStep==0)
    {
        static int Index=0, N=0;
        static double Start=0;
        const int Rates[]={30,60,90};
        if (Index<3)
        {
            if (!N)
            {
                PC->SetControlRotation(FRotator::ZeroRotator);
                Start=FPlatformTime::Seconds();
            }
            double Remaining=Start+double(N)/Rates[Index]-FPlatformTime::Seconds();
            if (Remaining>0) FPlatformProcess::SleepNoStats(float(Remaining));
            if (N<40)
                for (auto K:{EKeys::MouseX,EKeys::MouseY})
                    PC->InputKey(FInputKeyEventArgs(PC->GetLocalPlayer()->ViewportClient->Viewport,
                        INPUTDEVICEID_NONE,K,10.f,Dt,1,FPlatformTime::Cycles64()));
            if (++N==42)
            {
                auto R=PC->GetControlRotation().GetNormalized();
                Check(FMath::Abs(R.Yaw-48)<.01 && FMath::Abs(R.Pitch-48)<.01,
                    FString::Printf(TEXT("mouse cap=%d achieved=%.2f yaw=%.3f pitch=%.3f"),Rates[Index],41/(FPlatformTime::Seconds()-Start),R.Yaw,R.Pitch));
                N=0;
                ++Index;
                PC->SetControlRotation(FRotator::ZeroRotator);
            }
            return;
        }
    }
    if (Mode=="Resume")
    {
        static int32 Phase=0;
        if (Phase==0)
        {
            ++Phase;
            if (Settings) Check(Settings->Sensitivity==11,TEXT("saved sensitivity across processes"));
            Check(State->Stage==5 && !State->bPower && State->bOpen,TEXT("restore completion in another process"));
            if (Errors) { End(); return; }
            Input(EKeys::R);
        }
        else if (Phase==1)
        {
            ++Phase;
            Check(!State->Stage && !State->bPower && !State->bOpen && !State->bRadio && !State->bKitchen,TEXT("restart deterministic"));
            if (Errors) { End(); return; }
            Input(EKeys::F9);
        }
        else
        {
            Check(State->Stage==5 && State->bOpen,TEXT("F9 checkpoint after reset"));
            End();
        }
        return;
    }
    if (Mode=="Record")
    {
        if (TestStep==0) { Aim("TV",TvSpot,92); Wait=1; ++TestStep; return; }
        int32 Frame=TestStep++-1;
        if (Frame==0)
        {
            // Bypass synchronous PNG compression. Only bound in the one-shot QA process.
            UGameViewportClient::OnScreenshotCaptured().AddLambda([](int32 W,int32 H,const TArray<FColor>& Pixels)
            {
                static int32 Index=0;
                FString File=FPaths::ProjectSavedDir()/FString::Printf(TEXT("Phase1C1/Shots/take%03d.bgra"),Index++);
                FFileHelper::SaveArrayToFile(TArrayView<const uint8>(reinterpret_cast<const uint8*>(Pixels.GetData()),W*H*4),*File);
            });
            StartSample=FPlatformTime::Seconds();
            UAudioMixerBlueprintLibrary::StartRecordingOutput(this,30);
        }
        if (Frame==155) { End(); return; }
        if (Frame==154)
        {
            UAudioMixerBlueprintLibrary::StopRecordingOutput(this,EAudioRecordingExportType::WavFile,TEXT("Monsoon"),TEXT(""));
            Wait=2;
            return;
        }
        if (Frame==10) UseAt("TV");
        if (Frame==27) Input(EKeys::Q);
        if (Frame>=45 && Frame<92)
        {
            float T=FMath::SmoothStep(45.f,91.f,float(Frame));
            PC->SetControlRotation(FRotator(-27+T*13,-10+T*97,0));
        }
        if (Frame==98) Aim("Radio",Table,96);
        if (Frame==110) UseAt("Radio");
        if (Frame==131) { Input(EKeys::E); Pawn->SetActorLocation(FVector(251,101,90)); PC->SetControlRotation(FRotator(-3,-96,0)); }
        UE_LOG(LogTemp,Display,TEXT("DEADAIR FRAME %d %.6f"),Frame,FPlatformTime::Seconds()-StartSample);
        Capture(FString::Printf(TEXT("frame%03d"),Frame));
        Wait=.029f;
        return;
    }
    URealityGate* Radio=Gates["Radio"];
    URealityGate* Pot=Gates["Cooker"];
    URealityGate* Wall=Gates["Wall"];
    auto* TVMesh=Objects["TV"]->FindComponentByClass<UStaticMeshComponent>();
    const auto Light=[&](FName Group)
    {
        for (const auto& B:Bindings) if (B.Role=="Light" && B.Circuit==Group)
            return B.Target->FindComponentByClass<ULightComponent>();
        return static_cast<ULightComponent*>(nullptr);
    };
    auto Key=[PC](FKey K,bool Press)
    {
        PC->InputKey(FInputKeyEventArgs(PC->GetLocalPlayer()->ViewportClient->Viewport,
            INPUTDEVICEID_NONE,K,Press?IE_Pressed:IE_Released,FPlatformTime::Cycles64()));
    };
    auto Benchmark=[&](const TCHAR* Scene)
    {
        if (Mode=="Route") return true;
        if (Samples==0)
        {
            StartSample=FPlatformTime::Seconds();
            TotalUS=0;
        }
        else
        {
            double Now=FPlatformTime::Seconds();
            Frames.Add((Now-StartSample)*1000);
            StartSample=Now;
            GpuFrames.Add(FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles()));
            TotalUS+=WorkUS;
        }
        if (++Samples<=240) { --TestStep; Wait=0; return false; }
        else
        {
            double Sum=0;
            for (double Ms:Frames) Sum+=Ms;
            Frames.Sort();
            GpuFrames.Sort();
            UE_LOG(LogTemp,Display,TEXT("DEADAIR TIMING view=%s frames=%d fps=%.2f meanMs=%.3f p50Ms=%.3f p95Ms=%.3f p99Ms=%.3f medianGpuMs=%.3f directorUS=%.2f"),
                Scene,Frames.Num(),Frames.Num()*1000/Sum,Sum/Frames.Num(),Frames[120],Frames[227],Frames[237],GpuFrames[120],TotalUS/Frames.Num());
        }
        Frames.Reset();
        GpuFrames.Reset();
        Samples=0;
        return true;
    };
    int32 Step=TestStep++;
    Wait=.34f;
    switch (Step)
    {
    case 0:
        Wait=3;
        break;
    case 1:
    {
        auto Size=PC->GetLocalPlayer()->ViewportClient->Viewport->GetSizeXY();
        UE_LOG(LogTemp,Display,TEXT("DEADAIR VIEW %dx%d fpsCap=%.1f"),Size.X,Size.Y,IConsoleManager::Get().FindConsoleVariable(TEXT("t.MaxFPS"))->GetFloat());
        Check(Size==FIntPoint(1920,1080),TEXT("1080p viewport"));
        Check(State->Stage==0 && !State->bPower && !State->bRadio && !State->bKitchen && !State->bOpen,TEXT("initial state"));
        Check(FVector::Dist2D(Pawn->GetActorLocation(),FVector(93,249,0))<5,TEXT("player start"));
        Capture("01-arrival");
        break;
    }
    case 2:
        if (!Benchmark(TEXT("arrival"))) break;
        Key(EKeys::W,true);
        TestStep=45;
        Wait=.65f;
        break;
    case 45:
        Key(EKeys::W,false);
        Check(Pawn->GetActorLocation().X>170,TEXT("controller W movement"));
        TestStep=3;
        Aim("TV",FVector(119,242,90),94);
        break;
    case 3:
        Check(!Focus,TEXT("outside interaction reach"));
        Aim("Phone",FVector(145,331,90),65);
        break;
    case 4:
        UseAt("Phone");
        Check(!State->Stage,TEXT("early phone rejected"));
        Aim("Door",FVector(665,246,90),130);
        break;
    case 5:
        UseAt("Door");
        Check(!State->bOpen,TEXT("early door rejected"));
        Aim("Fuse",Panel,168);
        break;
    case 6:
        UseAt("Fuse");
        Check(!bCode,TEXT("missing fuse rejected"));
        Aim("Living",FVector(417,312,90),132);
        break;
    case 7:
        UseAt("Switch");
        Check(!Light("Living")->IsVisible(),TEXT("switch off"));
        UseAt("Switch");
        Check(Light("Living")->IsVisible(),TEXT("switch restore"));
        Aim("Kitchen",FVector(762,457,90),132);
        TestStep=47;
        break;
    case 47:
        UseAt("Switch");
        Check(!Light("Kitchen")->IsVisible(),TEXT("kitchen switch"));
        UseAt("Switch");
        Aim("Bedroom",FVector(769,33,90),137);
        break;
    case 48:
        UseAt("Switch");
        Check(!Light("Bedroom")->IsVisible(),TEXT("bedroom switch"));
        UseAt("Switch");
        Aim("Hall",FVector(591,42,90),134);
        break;
    case 49:
        UseAt("Switch");
        Check(!Light("Hall")->IsVisible(),TEXT("hall switch"));
        UseAt("Switch");
        Aim("Exit",FVector(121,117,90),120);
        break;
    case 50:
        UseAt("Exit");
        Check(State->Stage==0,TEXT("exit does not skip puzzle"));
        Aim("News",FVector(240,302,90),78);
        break;
    case 51:
        UseAt("News");
        Check(Inspecting!=nullptr,TEXT("newspaper inspection"));
        Input(EKeys::E);
        Aim("Radio",Table,98);
        break;
    case 52:
        Capture("01b-absent");
        Aim("Radio",FVector(624,545,90),98);
        TestStep=8;
        break;
    case 8:
        Check(Radio->Classify(PC)==ESight::Occluded,TEXT("opaque wall occlusion"));
        Check(!Focus,TEXT("wall blocks interaction"));
        Aim("Radio",Table,95);
        break;
    case 9:
        Check(Radio->Classify(PC)==ESight::Visible,TEXT("hidden object's incoming bounds visible"));
        Check(!Radio->Ready(PC,1,1),TEXT("cannot appear in sight"));
        PC->SetControlRotation(PC->GetControlRotation()+FRotator(0,44,0));
        break;
    case 10:
        Check(Radio->Classify(PC)==ESight::Visible && !Radio->Ready(PC,1,1),TEXT("partial FOV blocks transition"));
        Aim("TV",TvSpot,91);
        break;
    case 11:
        Input(EKeys::Q);
        Check(!State->bPower && State->Channel==1,TEXT("off set ignores tuning"));
        Key(EKeys::E,true);
        TestStep=46;
        break;
    case 46:
        Key(EKeys::E,false);
        TestStep=12;
        Check(State->bPower && TVMesh->GetMaterial(3)==Feeds[1],TEXT("TV static"));
        Check(Hiss && Hiss->IsPlaying() && Hiss->AttenuationOverrides.bSpatialize,TEXT("spatial static playing"));
        Input(EKeys::Q);
        Check(Radio->Classify(PC)==ESight::Outside,TEXT("out of field"));
        Radio->MaxChangeDistance=5;
        Check(!Radio->Ready(PC,1,1),TEXT("distance rule"));
        Radio->MaxChangeDistance=1600;
        Check(!Radio->Ready(PC,1,.01f),TEXT("blind dwell"));
        Radio->LastChange=GetWorld()->GetTimeSeconds();
        Radio->BlindTime=1;
        Check(!Radio->Ready(PC,1,.01f),TEXT("transition cooldown"));
        Wait=.85f;
        break;
    case 12:
        if (!Benchmark(TEXT("broadcast"))) break;
        Check(State->bRadio && Objects["Radio"]->GetActorEnableCollision() && TVMesh->GetMaterial(3)==Feeds[2],TEXT("channel 2 radio and collision"));
        Check(Hiss && !Hiss->IsPlaying(),TEXT("static stopped on channel 2"));
        Capture("02-feed");
        break;
    case 13:
        Input(EKeys::Q);
        PC->SetControlRotation(FRotator(0,-90,0));
        Wait=.94f;
        break;
    case 14:
        Check(!State->bRadio && !Objects["Radio"]->GetActorEnableCollision() && State->bKitchen && Wall->Current==1,TEXT("swap to kitchen, remove radio collision"));
        Check(Wall->GetOwner()->FindComponentByClass<UStaticMeshComponent>()->GetMaterial(0)==Wall->Variants[1].Surface,TEXT("kitchen surface replacement"));
        Aim("Cooker",KitchenSpot,117);
        break;
    case 15:
        UseAt("Cooker");
        Check(State->Stage==0 && Inspecting,TEXT("early inspection safe"));
        Input(EKeys::Q);
        Aim("TV",TvSpot,93);
        break;
    case 16:
        Input(EKeys::Q);
        PC->SetControlRotation(FRotator(0,-90,0));
        Wait=.94f;
        break;
    case 17:
        Check(!State->bKitchen && Wall->Current==0 && Pot->Current==0 && State->Channel==1,TEXT("channel wrap restores room"));
        Aim("TV",TvSpot,93);
        TestStep=44;
        Wait=.35f;
        break;
    case 44:
        Input(EKeys::Q);
        TestStep=18;
        Wait=.95f;
        break;
    case 18:
        Check(State->bRadio,TEXT("radio restored on retune"));
        Aim("Radio",Table,96);
        break;
    case 19:
        Check(Radio->Classify(PC)==ESight::Visible && !Radio->Ready(PC,0,1),TEXT("observed radio cannot disappear"));
        UseAt("Radio");
        Check(Inspecting && State->Stage==1 && Preview && !Objects["Radio"]->GetActorEnableCollision(),TEXT("radio pickup"));
        break;
    case 20:
        Capture("03-inspect");
        break;
    case 21:
        Input(EKeys::E);
        Check(!Inspecting && Objects["Radio"]->GetActorEnableCollision(),TEXT("put back"));
        Aim("TV",TvSpot,93);
        break;
    case 22:
        Input(EKeys::Q);
        PC->SetControlRotation(FRotator(0,-90,0));
        Wait=1;
        break;
    case 23:
        Check(State->bKitchen && State->Channel==3 && TVMesh->GetMaterial(3)==Feeds[3],TEXT("third feed"));
        Aim("Cooker",KitchenSpot,117);
        break;
    case 24:
        if (!Benchmark(TEXT("kitchen"))) break;
        Check(Light("Kitchen")->GetLightColor().B>Light("Kitchen")->GetLightColor().R,TEXT("kitchen light transformed"));
        Capture("04-kitchen");
        break;
    case 25:
        UseAt("Cooker");
        Check(State->Stage==2 && Inspecting,TEXT("recover fuse"));
        Input(EKeys::Q);
        Aim("Date",FVector(420,372,90),171);
        break;
    case 26:
        UseAt("Date");
        Check(Inspecting!=nullptr,TEXT("calendar clue"));
        Input(EKeys::Q);
        Aim("Fuse",Panel,168);
        break;
    case 27:
        Check(bInsideHall,TEXT("hall trigger entered with fuse"));
        UseAt("Fuse");
        for (int32 I=0;I<4;++I) Input(EKeys::One);
        Check(bCode && Digits.IsEmpty() && State->Stage==2,TEXT("bad code recoverable"));
        Input(EKeys::Q);
        Check(!bCode,TEXT("cancel panel"));
        UseAt("Fuse");
        Input(EKeys::Two); Input(EKeys::Three);
        break;
    case 28:
        Capture("05-panel");
        break;
    case 29:
        Input(EKeys::One); Input(EKeys::Zero);
        Check(!bCode && State->Stage==3,TEXT("door released"));
        Aim("Door",FVector(665,260,90),133);
        break;
    case 30:
        UseAt("Door");
        Wait=.25f;
        break;
    case 31:
        Check(DoorAlpha>0 && DoorAlpha<1,TEXT("continuous swing"));
        Wait=1;
        break;
    case 32:
        Check(DoorAlpha==1,TEXT("door open"));
        Capture("06-door");
        Aim("Door",FVector(660,238,90),118);
        break;
    case 33:
        UseAt("Door");
        Wait=1.25f;
        break;
    case 34:
        Check(DoorAlpha==0,TEXT("door closes"));
        UseAt("Door");
        Wait=1.15f;
        break;
    case 35:
        PC->SetControlRotation(FRotator(0,-90,0));
        Key(EKeys::W,true);
        Wait=.53f;
        break;
    case 36:
        Key(EKeys::W,false);
        Check(Pawn->GetActorLocation().Y<150 && Pawn->GetActorLocation().Z>80,TEXT("walk through open doorway"));
        Check(!DoorSafe(0),TEXT("door sweep protects player"));
        Aim("Bedside",FVector(843,31,90),85);
        break;
    case 37:
        UseAt("Bedside");
        Check(State->Stage==4 && !Light("BedLamp")->IsVisible(),TEXT("bedside relay"));
        Aim("Phone",FVector(138,341,90),64);
        break;
    case 38:
        UseAt("Phone");
        Check(State->Stage==5 && !State->bPower,TEXT("completion"));
        Wait=1;
        break;
    case 39:
        Check(!State->bKitchen && !State->bRadio,TEXT("completion restores apartment"));
        Capture("07-complete");
        break;
    default:
        End();
        break;
    }
#endif
}
