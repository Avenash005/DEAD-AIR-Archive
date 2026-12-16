#include "Home.h"
#include "Broadcast.h"
#include "AudioMixerBlueprintLibrary.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputKeyEventArgs.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "UnrealClient.h"
#include "DynamicRHI.h"
#include "UObject/GarbageCollection.h"

void UHomeOpening::Verify(float Dt)
{
#if !UE_BUILD_SHIPPING
    auto* Player=CastChecked<AApartmentVisitor>(PC->GetPawn());
    auto* View=PC->GetLocalPlayer()->ViewportClient->Viewport;
    const bool Record=D->RunMode=="Record", Route=D->RunMode=="Route";
    static int ResumeStep=0;
    static bool Reload=false;
    auto Check=[this](bool Good,const FString& Label){D->Check(Good,Label);};
    auto End=[this]()
    {
        UE_LOG(LogTemp,Display,TEXT("DEADAIR END errors=%d seated=%d"),D->Errors,int(Seated()));
        D->bTest=false;
        FPlatformMisc::RequestExit(false);
    };
    if (D->RunMode=="Resume")
    {
        if (ResumeStep==0)
        {
            Check(Seated() && Facts->Delivered && Facts->Prep==EPrep::Wrapped,TEXT("restore dinner in new process"));
            if (D->Errors) {End();return;}
            ResumeStep++;
            D->ReloadPuzzle(false);
        }
        else if (ResumeStep==1)
        {
            Check(!Facts->Entered && Facts->Prep==EPrep::Waiting && !Sat,TEXT("restart clears session"));
            if (D->Errors) {End();return;}
            ResumeStep++;
            D->ReloadPuzzle(true);
        }
        else {Check(Seated(),TEXT("checkpoint survives restart"));End();}
        return;
    }
    auto Now=FPlatformTime::Seconds();
    const bool Evening=D->ActorHasTag("Evening");
    if (Evening && (D->RunMode=="Presets" || D->RunMode=="Profiles"))
    {
        if (Delay>0) {Delay-=Dt;return;}
        int Index=Step/2;
        const bool Profiles=D->RunMode=="Profiles";
        const TCHAR* Scenes[]={TEXT("Ordinary"),TEXT("Failure"),TEXT("Lighter"),TEXT("Restored"),TEXT("Blackout"),TEXT("Escape")};
        if (Index>=(Profiles?6:9)) {End();return;}
        if (Step++%2==0)
        {
            D->Strike=10000;
            FVector Spot(93,243,90);
            FRotator Look(-9,-17,0);
            if (Profiles && Index==2) {Spot={209,302,90};Look={-30,58,0};}
            if (Profiles && Index==5) { Spot={290,237,90}; Look={-14,-157,0}; }
            if (!Profiles && Index/3==1) {Spot={252,311,90};Look={-41,74,0};}
            if (!Profiles && Index/3==2) {Spot={345,157,90};Look={-25,-26,0};}
            Player->SetActorLocation(Spot,false,nullptr,ETeleportType::TeleportPhysics);
            PC->SetControlRotation(Look);
            if (Profiles)
            {
                D->LightStudy(Index);
                Remaining=0;
                Facts->Entered=true;
            }
            else
            {
                D->Settings->Picture=Index%3;
                D->ApplyPicture();
            }
            Delay=2;
        }
        else
        {
            FString Name=Profiles?FString(Scenes[Index]):FString::Printf(TEXT("Preset%d-%d"),Index%3,Index/3);
            FString File=FPaths::ProjectSavedDir()/TEXT("Phase2B/Shots")/(Name+TEXT(".png"));
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(File),false,false,false);
            Delay=.45f;
        }
        return;
    }
    if (D->RunMode=="Gallery")
    {
        if (Delay>0) {Delay-=Dt;return;}
        struct Pose {const TCHAR* Name; double X,Y,Pitch,Yaw;};
        const Pose Views[]={
            {TEXT("Living"),93,243,-9,-17},{TEXT("Kitchen"),744,551,-18,-4},
            {TEXT("Table"),209,302,-30,58},{TEXT("Paper"),252,311,-41,74},
            {TEXT("Portrait"),142,362,1,91},{TEXT("TV"),345,157,-25,-26},
            {TEXT("Window"),274,126,-4,-100},{TEXT("Entry"),158,224,-28,-142},
            {TEXT("Bedroom"),713,-90,-18,5},{TEXT("Hall"),606,236,-6,2}};
        int Index=Step/2;
        if (Index>=UE_ARRAY_COUNT(Views)) {End();return;}
        auto V=Views[Index];
        if (Step++%2==0)
        {
            Player->SetActorLocation(FVector(V.X,V.Y,90),false,nullptr,ETeleportType::TeleportPhysics);
            PC->SetControlRotation(FRotator(V.Pitch,V.Yaw,0));
            Delay=Index?1.1f:2.f;
        }
        else
        {
            FString File=FPaths::ProjectSavedDir()/TEXT("Phase2B/Shots")/(FString(V.Name)+TEXT(".png"));
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(File),false,false,false);
            UE_LOG(LogTemp,Display,TEXT("LOOK %s %s %s"),V.Name,*Player->GetActorLocation().ToString(),*PC->GetControlRotation().ToString());
            Delay=.3f;
        }
        return;
    }
    if (Route && Step>=2)
    {
        if (Stamp)
        {
            const double Ms=(Now-Stamp)*1000;
            Times.Add(Ms);
            if (Ms>33.33)
                UE_LOG(LogTemp,Display,TEXT("HOME SLOW step=%d ms=%.2f gpuMs=%.2f gcAge=%.3f loading=%d"),
                    Step,Ms,FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles()),Now-GetLastGCTime(),int(IsAsyncLoading()));
        }
        Stamp=Now;
    }
    if (Record && Step>0 && Step<=35)
    {
        static double Next=0;
        if (Now>=Next && !FScreenshotRequest::IsScreenshotRequested())
        {
            UE_LOG(LogTemp,Display,TEXT("HOME FRAME %.6f"),Now-Stamp);
            FScreenshotRequest::RequestScreenshot(false);
            Next=Now+.065;
        }
    }
    if (Delay>0) {Delay-=Dt;return;}
    // Supplemental path through both interior openings without changing the pawn transform.
    if (Route && Step==3)
    {
        static int Leg=0;
        static double Started=Now;
        const FVector Path[]={{165,243,90},{640,242,90},{666,429,90},{793,494,90},
                              {666,424,90},{664,241,90},{449,241,90},{160,231,90}};
        if (Leg<UE_ARRAY_COUNT(Path))
        {
            FVector Travel=Path[Leg]-Player->GetActorLocation();
            Travel.Z=0;
            if (Travel.Size()<19 || Now-Started>5)
            {
                Check(Travel.Size()<19 && Player->GetActorLocation().Z>80,
                    FString::Printf(TEXT("kitchen round trip leg %d at %s"),Leg,*Player->GetActorLocation().ToString()));
                ++Leg;
                Started=Now;
            }
            else
            {
                Player->AddMovementInput(Travel.GetSafeNormal());
                PC->SetControlRotation(FMath::RInterpTo(PC->GetControlRotation(),Travel.Rotation(),Dt,7));
            }
            return;
        }
    }
    if (Reload && Step==0)
    {
        Check(Facts->Prep==EPrep::Wrapped && !Props["Hand"]->IsHidden() && Facts->Open,TEXT("midpoint bandage restored"));
        Step=21;
        Reload=false;
    }
    auto Key=[&](FKey K,bool Down=true)
    {
        PC->InputKey(FInputKeyEventArgs(View,INPUTDEVICEID_NONE,K,Down?IE_Pressed:IE_Released,FPlatformTime::Cycles64()));
    };
    auto Shot=[&](FString Name)
    {
        if (!Record && !Route) FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/(Evening?TEXT("Phase2B/Shots"):TEXT("Phase2A/Shots"))/(Name+TEXT(".png"))),false,false,false);
    };
    auto Aim=[&](FName Id,FVector P,float Z)
    {
        Player->GetCharacterMovement()->StopMovementImmediately();
        Player->SetActorLocation(P,false,nullptr,ETeleportType::TeleportPhysics);
        FVector Goal=Props[Id]->GetActorLocation();
        Goal.Z=Z;
        PC->SetControlRotation((Goal-P-FVector(0,0,75)).Rotation());
    };
    auto Act=[&](FName Id)
    {
        Check(Target==Id,FString::Printf(TEXT("aim %s hit %s"),*Id.ToString(),*Target.ToString()));
        if (Target==Id) Use();
    };
    auto& F=*Facts;
    Delay=Record?.72f:.34f;
    switch (Step++)
    {
    case 0:
        Check(View->GetSizeXY()==FIntPoint(1920,1080),TEXT("1080p"));
        Check(!F.Entered && Player->GetActorLocation().X<0 && D->Gates.IsEmpty(),TEXT("landing with observation puzzle disabled"));
        if (Record)
        {
            UGameViewportClient::OnScreenshotCaptured().AddLambda([Evening](int32 W,int32 H,const TArray<FColor>& Pixels){
                static int Frame=0;
                FString File=FPaths::ProjectSavedDir()/(Evening?TEXT("Phase2B"):TEXT("Phase2A"))/FString::Printf(TEXT("Shots/home%04d.bgra"),Frame++);
                FFileHelper::SaveArrayToFile(TArrayView<const uint8>(reinterpret_cast<const uint8*>(Pixels.GetData()),W*H*4),*File);
            });
            Stamp=Now;
            UAudioMixerBlueprintLibrary::StartRecordingOutput(this,50);
        }
        Delay=1.5;
        break;
    case 1: Shot("01-entry"); Key(EKeys::W); Delay=1.65f;break;
    case 2:
        Key(EKeys::W,false);
        Check(F.Entered && Remaining>0,FString::Printf(TEXT("walk through entrance and trigger greeting X=%.1f"),Player->GetActorLocation().X));
        Shot("02-arrival");
        if (!Record)
        {
            D->MenuInput(EKeys::Escape);
            D->MenuInput(EKeys::Right);
            Check(D->Settings->Sensitivity==11,TEXT("gain adjustment"));
            D->MenuInput(EKeys::Left);
            D->Row=5;
            float Before=D->Settings->Gain(true);
            D->MenuInput(EKeys::Left);
            Check(D->Settings->Gain(true)<Before,TEXT("ambience adjustment"));
            D->MenuInput(EKeys::Right);
            D->Row=11;
            D->MenuInput(EKeys::Right);
            Check(!D->Settings->Subtitles,TEXT("subtitle toggle"));
            D->MenuInput(EKeys::Left);
            if (Evening && !Route)
            {
                D->Row=12;
                int Prior=D->Settings->Picture;
                D->MenuInput(EKeys::Right);
                D->MenuInput(EKeys::Enter);
                auto* Read=Cast<UReceiverSettings>(UGameplayStatics::LoadGameFromSlot(D->SettingsSlot(),0));
                Check(Read && Read->Picture==(Prior+1)%3 && Read->Subtitles && Read->Sensitivity==10,TEXT("picture save and reload with existing controls"));
                D->MenuInput(EKeys::Escape);
                D->Row=12;
                D->MenuInput(EKeys::Left);
            }
            D->MenuInput(EKeys::Enter);
        }
        break;
    case 3: Aim("Selva",{141,210,90},138);break;
    case 4: Act("Selva");Check(F.Forecast,TEXT("forecast"));break;
    case 5: Shot("03-weather");Aim("Portrait",{155,324,90},167);break;
    case 6: Act("Portrait");Shot("04-photo");Aim("News",{221,303,90},79);break;
    case 7: Act("News");Shot("05-news");Aim("Arun",{323,250,90},133);break;
    case 8:
        Act("Arun");
        if (!Record)
        {
            Aim("TV",{339,118,90},92);
            Step=40;
        }
        else Aim("Stack",{830,603,90},92);
        break;
    case 40:
        Check(Target=="TV",TEXT("television focus"));
        Key(EKeys::E);
        break;
    case 41:
        Key(EKeys::E,false);
        Check(!F.TV,TEXT("E switches ordinary TV off"));
        Act("TV");
        Check(F.TV && !D->State->bKitchen && !D->State->bRadio,TEXT("TV on without reality changes"));
        Aim("Stack",{830,603,90},92);
        Step=9;
        break;
    case 9: Act("Stack");Check(!F.Plates,TEXT("early plates refused"));Aim("Meena",{760,465,90},130);break;
    case 10: Act("Meena");Act("Meena");Check(F.Prep==EPrep::Asked,TEXT("repeat help request"));break;
    case 11: Shot("06-kitchen");Aim("Veg",{840,563,90},94);break;
    case 12: Act("Veg");Check(F.Prep==EPrep::Washed,TEXT("rinse"));Aim("Prep",{837,512,90},93);break;
    case 13: Act("Prep");Check(F.Prep==EPrep::Hurt,TEXT("accident"));break;
    case 14: Shot("07-cut");Aim("Door",{663,262,90},138);break;
    case 15: Act("Door");Delay=1.25f;break;
    case 16:
        Check(D->DoorAlpha==1,TEXT("bedroom unlocked"));
        PC->SetControlRotation(FRotator(0,-90,0));Key(EKeys::W);Delay=.96f;break;
    case 17:
        Key(EKeys::W,false);
        Check(Player->GetActorLocation().Y<120 && Player->GetActorLocation().Z>80,TEXT("walk through bedroom"));
        Aim("Box",{871,48,90},64);break;
    case 18: Act("Box");Check(F.Prep==EPrep::Dressing,TEXT("retrieve dressing"));break;
    case 19: Shot("08-bandage");Key(EKeys::F);break;
    case 20:
        Key(EKeys::F,false);
        Check(F.Prep==EPrep::Wrapped && !Props["Hand"]->IsHidden(),TEXT("apply with F"));
        if (!Record && !Route && !D->Errors) {Reload=true;D->ReloadPuzzle(true);}
        break;
    case 21: Aim("Sleep",{750,-139,90},87);Delay=6.3f;break;
    case 22:
        Check(GuideShown && Remaining>0,TEXT("idle companion guidance"));
        Check(F.SleepTime>=6 && !Props["Sleep"]->IsHidden(),TEXT("Arun in bed"));
        Shot("09-sleep");Aim("Wire",{219,301,90},82);break;
    case 23: Act("Wire");Check(F.Cable,TEXT("collect charger"));Aim("Ravi",{249,198,90},68);break;
    case 24: Act("Ravi");Check(F.Delivered,TEXT("return charger"));break;
    case 25: Shot("10-return");Aim("Stack",{823,589,90},93);break;
    case 26: Act("Stack");Check(F.Plates,TEXT("collect plates"));break;
    case 27: Shot("11-plates");Aim("Mat",{228,254,90},2);break;
    case 28: Act("Mat");Check(F.Served,TEXT("set dinner"));break;
    case 29: Delay=1;break;
    case 30: Shot("12-gather");Delay=4;break;
    case 31:
        Check(Seated() && Sat && !Props["Meal3"]->IsHidden() && !Props["MeenaSeat"]->IsHidden(),TEXT("four seated places"));
        Shot("13-dinner");break;
    case 32: case 33: case 34: break;
    case 35:
        if (Record)
        {
            UAudioMixerBlueprintLibrary::StopRecordingOutput(this,EAudioRecordingExportType::WavFile,Evening?TEXT("Marina"):TEXT("Home"),TEXT(""));
            Delay=2;
        }
        if (Route)
        {
            Times.Sort();
            double Sum=0;
            for (double Ms:Times) Sum+=Ms;
            int N=Times.Num();
            int Tail=FMath::Max(1,FMath::CeilToInt(N*.01f));
            double Slow=0;
            for (int I=N-Tail;I<N;++I) Slow+=Times[I];
            UE_LOG(LogTemp,Display,TEXT("HOME DETAIL medianMs=%.3f low1=%.2f"),Times[N/2],1000*Tail/Slow);
            UE_LOG(LogTemp,Display,TEXT("HOME ROUTE n=%d fps=%.2f p95=%.2f p99=%.2f max=%.2f"),N,1000*N/Sum,Times[N*95/100],Times[N*99/100],Times.Last());
        }
        break;
    default: End();break;
    }
#endif
}
