#include "VeilMailTestEmailWidget.h"
#include "VeilMailClient.h"
#include "VeilMailSettings.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Framework/Application/SlateApplication.h"

#define LOCTEXT_NAMESPACE "VeilMailTestEmail"

void SVeilMailTestEmailWidget::Construct(const FArguments& InArgs)
{
    ChildSlot
    [
        SNew(SBox)
        .Padding(15)
        .MinDesiredWidth(400)
        [
            SNew(SVerticalBox)

            + SVerticalBox::Slot().AutoHeight().Padding(0, 5)
            [
                SNew(STextBlock)
                .Text(LOCTEXT("Title", "Send Test Email"))
                .Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
            ]

            + SVerticalBox::Slot().AutoHeight().Padding(0, 5)
            [
                SNew(SHorizontalBox)
                + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)
                [
                    SNew(STextBlock).Text(LOCTEXT("From", "From:"))
                ]
                + SHorizontalBox::Slot().FillWidth(1.0f)
                [
                    SAssignNew(FromField, SEditableTextBox)
                ]
            ]

            + SVerticalBox::Slot().AutoHeight().Padding(0, 5)
            [
                SNew(SHorizontalBox)
                + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)
                [
                    SNew(STextBlock).Text(LOCTEXT("To", "To:"))
                ]
                + SHorizontalBox::Slot().FillWidth(1.0f)
                [
                    SAssignNew(ToField, SEditableTextBox)
                ]
            ]

            + SVerticalBox::Slot().AutoHeight().Padding(0, 5)
            [
                SNew(SHorizontalBox)
                + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)
                [
                    SNew(STextBlock).Text(LOCTEXT("Subject", "Subject:"))
                ]
                + SHorizontalBox::Slot().FillWidth(1.0f)
                [
                    SAssignNew(SubjectField, SEditableTextBox)
                ]
            ]

            + SVerticalBox::Slot().AutoHeight().Padding(0, 5)
            [
                SNew(STextBlock).Text(LOCTEXT("Body", "HTML Body:"))
            ]

            + SVerticalBox::Slot().FillHeight(1.0f).Padding(0, 5)
            [
                SNew(SBox).MinDesiredHeight(150)
                [
                    SAssignNew(BodyField, SMultiLineEditableTextBox)
                    .Text(LOCTEXT("DefaultBody", "<h1>Test Email</h1><p>Sent from Unreal Engine Editor.</p>"))
                ]
            ]

            + SVerticalBox::Slot().AutoHeight().Padding(0, 10)
            [
                SNew(SButton)
                .HAlign(HAlign_Center)
                .OnClicked(this, &SVeilMailTestEmailWidget::OnSendClicked)
                .IsEnabled_Lambda([this]() { return !bSending; })
                [
                    SNew(STextBlock)
                    .Text_Lambda([this]() { return bSending ? LOCTEXT("Sending", "Sending...") : LOCTEXT("Send", "Send Email"); })
                ]
            ]

            + SVerticalBox::Slot().AutoHeight().Padding(0, 5)
            [
                SAssignNew(StatusText, STextBlock)
                .Text(FText::GetEmpty())
            ]
        ]
    ];
}

void SVeilMailTestEmailWidget::OpenWindow()
{
    TSharedRef<SWindow> Window = SNew(SWindow)
        .Title(LOCTEXT("WindowTitle", "VeilMail - Send Test Email"))
        .ClientSize(FVector2D(450, 450))
        .SupportsMinimize(false)
        .SupportsMaximize(false)
        [
            SNew(SVeilMailTestEmailWidget)
        ];

    FSlateApplication::Get().AddWindow(Window);
}

FReply SVeilMailTestEmailWidget::OnSendClicked()
{
    const auto* Settings = UVeilMailSettings::Get();
    if (Settings->ApiKey.IsEmpty())
    {
        StatusText->SetText(LOCTEXT("NoKey", "Error: Set your API key in Project Settings > VeilMail"));
        return FReply::Handled();
    }

    bSending = true;
    StatusText->SetText(LOCTEXT("SendingStatus", "Sending..."));

    auto* Client = UVeilMailClient::CreateClient(Settings->ApiKey, Settings->BaseUrl);
    Client->AddToRoot(); // prevent GC

    FString From = FromField->GetText().ToString();
    FString To = ToField->GetText().ToString();
    FString Subject = SubjectField->GetText().ToString();
    FString Body = BodyField->GetText().ToString();

    FOnVeilMailResponse Delegate;
    TWeakPtr<SVeilMailTestEmailWidget> WeakThis = SharedThis(this);

    Delegate.BindLambda([WeakThis, Client](bool bSuccess, const FVeilMailResponse& Response)
    {
        auto Pinned = WeakThis.Pin();
        if (!Pinned.IsValid()) return;

        if (bSuccess)
        {
            FString Id = TEXT("unknown");
            if (Response.JsonObject.IsValid())
                Response.JsonObject->TryGetStringField(TEXT("id"), Id);
            Pinned->StatusText->SetText(FText::FromString(FString::Printf(TEXT("Email sent! ID: %s"), *Id)));
        }
        else
        {
            Pinned->StatusText->SetText(FText::FromString(FString::Printf(TEXT("Error: %s"), *Response.ErrorMessage)));
        }

        Pinned->bSending = false;
        Client->RemoveFromRoot();
    });

    Client->SendEmail(From, To, Subject, Body, Delegate);

    return FReply::Handled();
}

#undef LOCTEXT_NAMESPACE
