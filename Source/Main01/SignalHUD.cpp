#include "Broadcast.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

FString ABroadcastDirector::Objective() const
{
    switch (State->Stage)
    {
    case 0:
        if (!State->bPower) return TEXT("Find the CRT and power it on.");
        return State->Channel!=2 ? TEXT("Tune channel 02. Compare its picture to the room.") :
            TEXT("Find the radio on the dining table. Look away if it is missing.");
    case 1:
        return State->bPower && State->Channel==3 ? TEXT("Inspect the cooker in the kitchen. Look away to let the signal settle.") :
            TEXT("Tune the living room TV to channel 03.");
    case 2: return TEXT("Find the calendar date. Fit the fuse at the corridor panel.");
    case 3: return TEXT("Open the bedroom door. Switch off the bedside lamp.");
    case 4: return TEXT("Answer the phone beside the apartment entrance.");
    default: return TEXT("The line is clear. You have broken the loop.");
    }
}

FString ABroadcastDirector::Prompt() const
{
    if (!Focus) return TEXT("");
    FName Id=Focus->Role;
    if (Id=="TV") return State->bPower ? TEXT("E   Power off       Q   Next channel") : TEXT("E   Power on");
    if (Id=="Switch") return TEXT("E   Toggle ")+Focus->Circuit.ToString()+TEXT(" lights");
    if (Id=="Door") return State->Stage<3 ? TEXT("E   Try bedroom lock") : State->bOpen ? TEXT("E   Close door") : TEXT("E   Open door");
    if (Id=="Exit") return TEXT("E   Check front door");
    if (Id=="Fuse") return TEXT("E   Fuse panel");
    if (Id=="News") return TEXT("E   Read newspaper");
    if (Id=="Date") return TEXT("E   Inspect calendar");
    if (Id=="Phone") return TEXT("E   Answer telephone");
    if (Id=="Bedside") return TEXT("E   Check bedside lamp");
    return TEXT("E   Pick up and inspect ")+Id.ToString().ToLower();
}

void ABroadcastHUD::DrawHUD()
{
    Super::DrawHUD();
    auto* D=Cast<ABroadcastDirector>(UGameplayStatics::GetActorOfClass(this,ABroadcastDirector::StaticClass()));
    if (!D || !D->State || !Canvas) return;
    const float W=Canvas->SizeX,H=Canvas->SizeY;
    const float S=FMath::Min(W/1280,H/720);
    auto* Font=GEngine->GetMediumFont();
    const FLinearColor Paper(.99f,.91f,.72f),Gold(1,.58f,.18f),Mint(.42f,1,.83f),Ink(.009f,.016f,.019f,.86f);
    auto Label=[&](const FString& Text,float X,float Y,float Scale,FLinearColor Color,bool Center=false)
    {
        float TW,TH;
        GetTextSize(Text,TW,TH,Font,Scale*S);
        DrawText(Text,Color,X-(Center?TW*.5f:0),Y,Font,Scale*S);
    };
    auto Strip=[&](const FString& Text,float Y,FLinearColor Color)
    {
        if (Text.IsEmpty()) return;
        float TW,TH;
        GetTextSize(Text,TW,TH,Font,1.25f*S);
        DrawRect(Ink,(W-TW)*.5f-15*S,Y-7*S,TW+30*S,TH+15*S);
        Label(Text,W*.5f,Y,1.25f,Color,true);
    };
    const auto* Save=D->State.Get();
    DrawRect(Ink,25*S,23*S,660*S,67*S);
    DrawRect(Gold,25*S,23*S,3*S,67*S);
    Label(FString::Printf(TEXT("DEAD AIR    /    CHENNAI 1998      +      %02d / 05"),Save->Stage),44*S,32*S,1.07f,Gold);
    Label(D->Objective(),44*S,56*S,1.14f,Paper);
    if (Save->bPower)
    {
        DrawRect(Ink,W-137*S,23*S,110*S,40*S);
        Label(FString::Printf(TEXT("CH   0%d"),Save->Channel),W-82*S,31*S,1.6f,Mint,true);
    }
    if (D->bCode)
    {
        DrawRect(Ink,W*.5f-226*S,H*.5f-86*S,452*S,172*S);
        Label(TEXT("FUSE PANEL    /    DD MM"),W*.5f,H*.5f-63*S,1.55f,Gold,true);
        Label(D->Digits+FString::ChrN(D->AccessCode.Len()-D->Digits.Len(),'-'),W*.5f,H*.5f-23*S,2.7f,Paper,true);
        Label(TEXT("0-9   Enter      Backspace   Erase      Q   Cancel"),W*.5f,H*.5f+41*S,1.08f,Mint,true);
    }
    else if (D->Inspecting)
    {
        Strip(D->InspectText,H-152*S,Paper);
        Strip(TEXT("A / D   Rotate       E   Put back"),H-100*S,Mint);
    }
    else
    {
        DrawRect(Ink,W*.5f-3*S,H*.5f-3*S,6*S,6*S);
        DrawRect(D->Focus?Gold:Paper,W*.5f-2*S,H*.5f-2*S,4*S,4*S);
        Strip(D->Prompt(),H-99*S,Mint);
        if (Save->Stage==5) Strip(TEXT("TRANSMISSION COMPLETE    /    R   Play again"),H*.30f,Gold);
    }
    if (D->NoticeTime>0 && !D->Inspecting) Strip(D->Notice,H-197*S,Gold);
    if (!D->Busy()) Strip(TEXT("WASD   Move      Mouse   Look      F5   Save      F9   Restore      R   Restart"),H-40*S,Paper);
}
