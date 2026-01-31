#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Input/SMultiLineEditableTextBox.h"

class VEILMAILEDITOR_API SVeilMailTestEmailWidget : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SVeilMailTestEmailWidget) {}
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs);

    static void OpenWindow();

private:
    FReply OnSendClicked();

    TSharedPtr<SEditableTextBox> FromField;
    TSharedPtr<SEditableTextBox> ToField;
    TSharedPtr<SEditableTextBox> SubjectField;
    TSharedPtr<SMultiLineEditableTextBox> BodyField;
    TSharedPtr<STextBlock> StatusText;

    bool bSending = false;
};
