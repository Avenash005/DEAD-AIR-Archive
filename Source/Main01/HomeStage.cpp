#include "Home.h"
#include "Broadcast.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Camera/CameraComponent.h"

void UHomeOpening::Focus()
{
    Target=NAME_None;
    Prompt.Reset();
    FVector Eye;
    FRotator Look;
    PC->GetPlayerViewPoint(Eye,Look);
    auto& F=*Facts;
    double Best=1;
    // Score a small aim cone around each handle, with a hard wall and reach test.
    auto Try=[&](FName Key,double Height,double Width,const TCHAR* Text)
    {
        auto* Actor=Props.FindChecked(Key);
        if (Actor->IsHidden()) return;
        FVector Point=Actor->GetActorLocation()+FVector(0,0,Height);
        FVector Delta=Point-Eye;
        double Range=Delta.Size();
        double Along=Delta.Dot(Look.Vector());
        if (Along<0 || Range>210) return;
        double Score=(Delta-Look.Vector()*Along).Size()/(Width+Range*.045);
        if (Score>=Best) return;
        FCollisionQueryParams Query(SCENE_QUERY_STAT(HomeUse),true,PC->GetPawn());
        FHitResult Hit;
        if (GetWorld()->LineTraceSingleByChannel(Hit,Eye,Point,ECC_Visibility,Query)
            && Hit.GetActor()!=Actor && Hit.Distance<Range-9) return;
        Target=Key;
        Prompt=FString(TEXT("E    "))+Text;
        Best=Score;
    };
    Try("Meena",131,40,Ritual?TEXT("Talk to Mani"):TEXT("Talk to Meena"));
    Try("Selva",134,38,TEXT("Talk to Selva"));
    Try("Ravi",64,32,F.Cable&&!F.Delivered?TEXT("Give Ravi his charger"):TEXT("Talk to Ravi"));
    if (!F.SleepTime) Try("Arun",131,39,TEXT("Ask Arun how he feels"));
    Try("News",1,17,TEXT("Read the paper"));
    Try("Portrait",0,23,TEXT("Look at the photograph"));
    Try("TV",27,24,F.TV?TEXT("Switch TV off"):TEXT("Switch TV on"));
    if (!F.Open) Try("Door",136,52,TEXT("Open bedroom"));
    Try("Box",7,15,F.Prep==EPrep::Hurt?TEXT("Take a bandage"):TEXT("Check first aid"));
    Try("Wire",4,11,TEXT("Pick up charger"));
    Try("Veg",6,11,TEXT("Rinse vegetables"));
    Try("Prep",4,17,TEXT("Chop vegetables"));
    Try("Stack",5,13,TEXT("Collect plates"));
    if (F.Plates) Try("Mat",2,44,TEXT("Set out dinner"));
}

void UHomeOpening::Present(float Dt)
{
    auto& F=*Facts;
    if (F.Open && D->DoorAlpha<1)
    {
        float Next=FMath::Min(1.f,D->DoorAlpha+Dt/.9f);
        if (D->DoorSafe(Next)) D->SetDoor(Next);
        else if (Remaining<=0) Tell(TEXT("Step back to let the bedroom door open."));
    }
    auto Show=[this](FName K,bool On){Props.FindChecked(K)->SetActorHiddenInGame(!On);};
    Show("Wire",!F.Cable);
    Show("Stack",!F.Plates);
    Props["Stack"]->SetActorEnableCollision(!F.Plates);
    Show("Veg",F.Prep<EPrep::Washed);
    Show("Prep",F.Prep<EPrep::Hurt);
    Show("Cut",F.Prep>=EPrep::Hurt);
    Show("Hand",F.Prep==EPrep::Wrapped && !Seated());
    if (F.Prep==EPrep::Wrapped)
    {
        FVector Eye;
        FRotator Look;
        PC->GetPlayerViewPoint(Eye,Look);
        const float Scale=FMath::Tan(FMath::DegreesToRadians(D->Settings->Fov*.5f));
        Props["Hand"]->SetActorLocationAndRotation(Eye+Look.RotateVector(FVector(36,18*Scale,-16*Scale)),Look+FRotator(4,-18,0));
    }
    auto Move=[this](FName K,float T,TArray<FVector> Path)
    {
        int Index=FMath::Min(int(T),Path.Num()-2);
        FVector A=Path[Index], B=Path[Index+1];
        FVector P=FMath::Lerp(A,B,FMath::Clamp(double(T-Index),0.,1.));
        P.Z+=FMath::Abs(FMath::Sin(T*11))*2;
        Props[K]->SetActorLocationAndRotation(P,FRotator(0,(B-A).Rotation().Yaw+180,0));
    };
    if (F.Prep==EPrep::Wrapped) F.SleepTime=FMath::Min(6.f,F.SleepTime+Dt);
    Show("Arun",F.SleepTime<6);
    Show("Sleep",F.SleepTime>=6);
    if (F.SleepTime>0 && F.SleepTime<6)
        Move("Arun",F.SleepTime*5/6,{{441,354,0},{455,246,0},{553,242,0},{661,229,0},{663,70,0},{763,-63,0}});
    if (F.SleepTime>=6) Props["Sleep"]->SetActorRotation(FRotator(-90,0,0));
    if (F.Served && !Seated())
    {
        F.DinnerTime=FMath::Min(5.f,F.DinnerTime+Dt);
        Move("Meena",F.DinnerTime,{{876,401,0},{772,387,0},{692,247,0},{540,247,0},{404,248,0},{339,222,0}});
        Move("Selva",F.DinnerTime*.5f,{{215,63,0},{183,95,0},{188,103,0}});
        if (Seated())
        {
            Tell(TEXT("Meena   /   Saapdalaam. Mazhai nikkave illa."),TEXT("Let's eat. Listen to that rain."));
            Save();
        }
    }
    if (F.Served && F.DinnerTime>=4 && !(Ritual && (Resuming || F.Night>=ENight::Retreat)))
    {
        D->Fade=1-FMath::Abs(F.DinnerTime-4.5f)*2;
        if (F.DinnerTime>=4.5f && !Sat)
        {
            Sat=true;
            auto* Visitor=CastChecked<AApartmentVisitor>(PC->GetPawn());
            Visitor->SetActorLocation(FVector(177,252,90));
            Visitor->Eye->SetRelativeLocation(FVector(0,0,-5));
            PC->SetControlRotation(FRotator(-14,-43,0));
        }
    }
    for (FName K:{FName("Meena"),FName("Selva"),FName("Ravi")})
    {
        Show(K,!Seated());
        Show(FName(*(K.ToString()+TEXT("Seat"))),Seated());
        auto* Actor=Props[K];
        if (!F.Served || K=="Ravi")
        {
            auto M=Base[K];
            const bool Talking=Target==K && Remaining>0;
            const float Yaw=Talking?(PC->GetPawn()->GetActorLocation()-M.GetLocation()).Rotation().Yaw+180:
                M.Rotator().Yaw+4*FMath::Sin(Age*1.4+M.GetLocation().X);
            Actor->SetActorRotation(FMath::RInterpTo(Actor->GetActorRotation(),FRotator(K=="Meena"?3*FMath::Sin(Age*3):0,Yaw,0),Dt,4));
        }
    }
    if (Ritual && Seated()) return;
    for (int I=0;I<4;++I) Show(FName(*FString::Printf(TEXT("Meal%d"),I)),F.Served && F.DinnerTime>I*.28f);
}
