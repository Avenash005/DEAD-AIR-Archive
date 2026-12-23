#include "Broadcast.h"
#include "Home.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

FString ABroadcastDirector::Objective() const
{
    switch (State->Stage)
    {
    case 0:
        if (!State->bPower) return TEXT("Turn on the television beside the clock.");
        return State->Channel!=2 ? TEXT("Tune channel 02. Compare its picture to the room.") :
            TEXT("Look away from the dining table, then check it for a radio.");
    case 1:
        return State->bPower && State->Channel==3 ? TEXT("Look away from the kitchen, then inspect the cooker.") :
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
    if (D->Settings)
    {
        auto Veil=[&](float Alpha){DrawRect(FLinearColor(.003f,.009f,.012f,FMath::Clamp(Alpha,0.f,1.f)),0,0,W,H);};
        if (D->Menu)
        {
            Veil(.58f);
            auto& P=*D->Settings;
            auto On=[](bool V)->FString{return V?TEXT("ON"):TEXT("OFF");};
            auto Percent=[](int N){return FString::FromInt(N)+TEXT(" %");};
            const bool Retro=D->ActorHasTag("Evening");
            FString Values[]={FString::Printf(TEXT("%.1f x"),P.Sensitivity*.1),On(P.Smooth),FString::FromInt(P.Fov),
                On(P.Reduced),Percent(P.Master),Percent(P.Ambience),Percent(P.Effects),Percent(P.Dialogue),
                P.Dense?TEXT("HEAVY"):TEXT("LIGHT"),P.Shadows?TEXT("HIGH"):TEXT("LOW"),P.Detail?TEXT("HIGH"):TEXT("LOW"),On(P.Subtitles),
                P.Picture==0?TEXT("Clean Retro"):P.Picture==1?(D->Signal?TEXT("Distorted PSX"):TEXT("Classic PSX")):(D->Signal?TEXT("Nightmare"):TEXT("Distorted Horror")),Percent(P.Scares),
                Percent(P.Jitter),Percent(P.Interference),Percent(P.Fringe),Percent(P.Warp)};
            const TCHAR* Names[]={TEXT("Mouse sensitivity"),TEXT("Mouse smoothing"),TEXT("Field of view"),D->FinalRoute?TEXT("Reduce flashes & motion"):TEXT("Reduce flashes"),
                TEXT("Master"),TEXT("Ambience"),TEXT("Effects"),TEXT("Dialogue"),TEXT("Rain"),TEXT("Shadows"),TEXT("Exterior detail"),TEXT("English subtitles"),TEXT("Picture"),TEXT("Scare audio"),
                TEXT("Geometry jitter"),TEXT("Analog interference"),TEXT("Colour fringe"),TEXT("Screen warp")};
            float X=W*.5f-251*S,Y=H*.5f-294*S;
            DrawRect(Ink,X-31*S,Y-13*S,564*S,613*S);
            DrawRect(Gold,X-31*S,Y-13*S,564*S,3*S);
            Label(TEXT("DEAD AIR     /     PAUSED"),X,Y+9*S,2,Gold);
            for (int I=0;I<(D->Signal?18:D->ActorHasTag("Echo")?14:Retro?13:D->Home?12:11);++I)
            {
                float B=Y+(75+I*(D->Signal?26:D->ActorHasTag("Echo")?33:Retro?35:D->Home?38:41))*S;
                bool Hot=D->Row==I;
                if (Hot) DrawRect(Mint,X-10*S,B-3*S,516*S,(D->Signal?26:35)*S);
                Label(Names[I],X,B,D->Signal?1.15f:1.35f,Hot?Ink:Paper);
                Label(Values[I],X+(I==12?394:422)*S,B,D->Signal?1.15f:I==12?1.18f:1.35f,Hot?Ink:Mint,true);
            }
            Label(TEXT("UP / DOWN   Select      LEFT / RIGHT   Change      ENTER   Save & return"),X,Y+548*S,1.04f,Paper);
            return;
        }
        auto Final=D->Home?D->Home->EndingBeat():EFinalBeat::Recovery;
        double At=D->Home?D->Home->EndingTime():0;
        if (Final>=EFinalBeat::Snow)
        {
            DrawRect(FLinearColor::Black,0,0,W,H);
            if (Final==EFinalBeat::Snow)
            {
                FRandomStream Noise(D->Settings->Reduced?23:int(At*19));
                for (int I=0;I<670;++I)
                {
                    float V=Noise.FRandRange(.01,.36)*(D->Settings->Reduced?.17f:.69f);
                    DrawRect({V,V,V,1},Noise.FRand()*W,Noise.FRand()*H,Noise.FRand()*190*S,1.6*S);
                }
                return;
            }
            if (Final==EFinalBeat::Credits)
            {
                auto Credit=[&](const TCHAR* Words,float Y,float Size,FLinearColor Color)
                {Label(Words,W*.5f,H*Y,Size,Color,true);};
                Credit(TEXT("DEAD AIR"),.14,3.2f,Paper);
                Credit(TEXT("CHENNAI    /    OCTOBER 1998"),.24,1.18f,Gold);
                Credit(TEXT("Development and contributors     /     Credits pending"),.37,1.35f,Paper);
                Credit(TEXT("Original models, artwork and sound     /     DEAD AIR project"),.43,1.35f,Paper);
                Credit(TEXT("Unreal Engine 5.9     /     Epic Games     +     Blender 5.3"),.49,1.35f,Paper);
                Credit(TEXT("AI-assisted development     /     OpenAI Codex"),.55,1.35f,Paper);
                Credit(TEXT("Additional attribution and voice performances pending"),.61,1.16f,Paper);
                if (At>1) Credit(TEXT("ENTER   Main menu        R   New game        ESC   Settings        X   Exit"),.81,1.26f,Mint);
                return;
            }
        }
        if (D->Title || D->Finish>0 || Final==EFinalBeat::EndTitle)
        {
            bool End=!D->Title;
            float A=End?FMath::SmoothStep(0.f,1.1f,D->Finish):1.f;
            Veil((End?.91f:.63f)*A);
            bool Last=Final==EFinalBeat::EndTitle;
            if (Last) A=1;
            if (A<.55f) return;
            float X=W*.115f,Y=H*.32f;
            for (int I=0;I<31;++I)
                DrawRect(I==16?Gold:Mint,X+I*9*S,Y-(I%5?7:15)*S,2*S,(I==16?27:I%5?7:15)*S);
            Label(TEXT("C H E N N A I     /     23 OCT 1998      +      23.10"),X,Y+27*S,1.18f,Gold);
            // Draw the receiver lettering at screen resolution.
            static const TMap<TCHAR,TArray<int>> Glyphs={
                {'D',{30,17,17,17,17,17,30}}, {'E',{31,16,16,30,16,16,31}},
                {'A',{14,17,17,31,17,17,17}}, {'I',{31,4,4,4,4,4,31}},
                {'R',{30,17,17,30,20,18,17}}, {'L',{16,16,16,16,16,16,31}},
                {'N',{17,25,25,21,19,19,17}}, {'C',{15,16,16,16,16,16,15}}
            };
            const FString Heading=End && !Last?TEXT("LINE CLEAR"):TEXT("DEAD AIR");
            for (int I=0;I<Heading.Len();++I)
                if (const auto* Rows=Glyphs.Find(Heading[I]))
                    for (int J=0;J<7;++J)
                        for (int K=0;K<5;++K)
                            if ((*Rows)[J] & (16>>K))
                                DrawRect(Paper,X+(I*61+K*10)*S,Y+(76+J*10)*S,9*S,9*S);
            if (Last) return;
            if (D->FinalRoute)
            {
                Label(TEXT("ENTER    New game           ESC    Settings           X    Exit"),X,Y+277*S,1.38f,Paper);
                return;
            }
            Label(End?TEXT("05 / 05     The transmission has ended."):TEXT("A signal in the monsoon"),X,Y+175*S,1.6f,Mint);
            Label(End?TEXT("R    Play again                  ESC    Settings"):TEXT("ENTER    Begin                  ESC    Settings"),X,Y+277*S,1.38f,Paper);
            return;
        }
        if (auto* Opening=D->Home.Get())
        {
            if (Opening->Remaining>0)
            {
                Strip(Opening->Line,H-153*S,Paper);
                if (D->Settings->Subtitles) Strip(Opening->Translation,H-114*S,Gold);
            }
            if (!Opening->Prompt.IsEmpty())
            {
                DrawRect(Paper,W*.5f-1.5*S,H*.5f-1.5*S,3*S,3*S);
                Strip(Opening->Prompt,H-57*S,Mint);
            }
#if !UE_BUILD_SHIPPING
            if (D->bTest && !Opening->DebugText().IsEmpty()) Label(Opening->DebugText(),32*S,26*S,1.1f,Mint);
#endif
            if (D->WakeRoute && D->Fade>=1)
            {
                DrawRect(FLinearColor::Black,0,0,W,H);
                if (Final!=EFinalBeat::Recovery && !Opening->Prompt.IsEmpty()) Strip(Opening->Prompt,H-57*S,Mint);
            }
            else Veil(D->Fade);
            return;
        }
        if (D->Roll>0)
        {
            FLinearColor Scan=Mint;
            Scan.A=.19f*D->Roll;
            DrawRect(Scan,0,H*(1-D->Roll),W,4*S);
        }
        if (D->Feedback>0)
        {
            float R=(6+9*(1-D->Feedback))*S;
            DrawRect(Gold,W*.5f-R,H*.5f,2*S,2*S);
            DrawRect(Gold,W*.5f+R,H*.5f,2*S,2*S);
        }
    }
    float ObjectiveWidth, ObjectiveHeight;
    GetTextSize(D->Objective(),ObjectiveWidth,ObjectiveHeight,Font,1.14f*S);
    DrawRect(Ink,25*S,23*S,FMath::Max(310*S,ObjectiveWidth+40*S),67*S);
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
    if (!D->Busy() && (!D->Settings || D->StormTime<11))
        Strip(TEXT("WASD   Move      Mouse   Look      ESC   Settings      F5   Save      F9   Restore      R   Restart"),H-40*S,Paper);
    if (D->Fade>0) DrawRect(FLinearColor(0,0,0,FMath::Min(1.f,D->Fade)),0,0,W,H);
}
