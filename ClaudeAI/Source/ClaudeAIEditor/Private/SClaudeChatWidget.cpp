#include "SClaudeChatWidget.h"
#include "ClaudeAISubsystem.h"
#include "ClaudeAIBlueprintLibrary.h"
#include "Engine/GameInstance.h"
#include "Editor.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/SBoxPanel.h"

#define LOCTEXT_NAMESPACE "SClaudeChatWidget"

const FLinearColor SClaudeChatWidget::UserColor      = FLinearColor(0.2f, 0.6f, 1.0f);
const FLinearColor SClaudeChatWidget::AssistantColor = FLinearColor(0.4f, 0.9f, 0.5f);
const FLinearColor SClaudeChatWidget::SystemColor    = FLinearColor(0.8f, 0.8f, 0.8f);

void SClaudeChatWidget::Construct(const FArguments& InArgs)
{
	ChildSlot
	[
		SNew(SVerticalBox)

		// ---- Chat history ----
		+ SVerticalBox::Slot()
		.FillHeight(1.0f)
		.Padding(4.0f)
		[
			SNew(SBorder)
			.BorderImage(FEditorStyle::GetBrush("ToolPanel.DarkGroupBorder"))
			[
				SAssignNew(ScrollBox, SScrollBox)
				+ SScrollBox::Slot()
				[
					SAssignNew(MessageContainer, SVerticalBox)
				]
			]
		]

		// ---- Input row ----
		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(4.0f, 0.0f, 4.0f, 4.0f)
		[
			SNew(SHorizontalBox)

			+ SHorizontalBox::Slot()
			.FillWidth(1.0f)
			[
				SAssignNew(InputBox, SEditableTextBox)
				.HintText(LOCTEXT("InputHint", "Ask Claude anything about your Unreal project..."))
				.OnTextCommitted_Lambda([this](const FText& Text, ETextCommit::Type CommitType)
				{
					if (CommitType == ETextCommit::OnEnter)
					{
						SendCurrentInput();
					}
				})
			]

			+ SHorizontalBox::Slot()
			.AutoWidth()
			.Padding(4.0f, 0.0f, 0.0f, 0.0f)
			[
				SNew(SButton)
				.Text(LOCTEXT("SendButton", "Send"))
				.IsEnabled_Lambda([this]() { return CanSend(); })
				.OnClicked(this, &SClaudeChatWidget::OnSendClicked)
			]

			+ SHorizontalBox::Slot()
			.AutoWidth()
			.Padding(4.0f, 0.0f, 0.0f, 0.0f)
			[
				SNew(SButton)
				.Text(LOCTEXT("ClearButton", "Clear"))
				.OnClicked(this, &SClaudeChatWidget::OnClearClicked)
			]
		]
	];

	AppendMessage(TEXT("System"),
		TEXT("Claude AI is ready. Ask anything about your Unreal Engine project — Blueprint help, C++ patterns, content creation tips, and more."),
		SystemColor);
}

FReply SClaudeChatWidget::OnSendClicked()
{
	SendCurrentInput();
	return FReply::Handled();
}

FReply SClaudeChatWidget::OnClearClicked()
{
	ConversationHistory.Empty();
	if (MessageContainer.IsValid())
	{
		MessageContainer->ClearChildren();
	}
	AppendMessage(TEXT("System"), TEXT("Conversation cleared."), SystemColor);
	return FReply::Handled();
}

void SClaudeChatWidget::SendCurrentInput()
{
	if (!CanSend())
	{
		return;
	}

	const FString UserText = InputBox->GetText().ToString().TrimStartAndEnd();
	if (UserText.IsEmpty())
	{
		return;
	}

	InputBox->SetText(FText::GetEmpty());

	AppendMessage(TEXT("You"), UserText, UserColor);

	FClaudeMessage UserMsg;
	UserMsg.Role = EClaudeRole::User;
	UserMsg.Content = UserText;
	ConversationHistory.Add(UserMsg);

	bWaitingForResponse = true;
	AppendMessage(TEXT("Claude"), TEXT("...thinking..."), SystemColor);

	// Obtain subsystem via the editor's PIE game instance if available, otherwise
	// use a transient game instance created by the editor.
	UClaudeAISubsystem* Subsystem = nullptr;
	if (UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr)
	{
		if (UGameInstance* GI = World->GetGameInstance())
		{
			Subsystem = GI->GetSubsystem<UClaudeAISubsystem>();
		}
	}

	if (!Subsystem)
	{
		FClaudeResponse ErrorResponse;
		ErrorResponse.bSuccess = false;
		ErrorResponse.ErrorMessage = TEXT("Could not obtain ClaudeAISubsystem. Make sure a GameInstance is available.");
		OnClaudeResponse(ErrorResponse);
		return;
	}

	const FString SystemPrompt = TEXT(
		"You are an expert Unreal Engine developer assistant integrated directly into the UE editor. "
		"Answer questions about Blueprints, C++, the Unreal API, content creation, and game design. "
		"Keep answers concise and practical.");

	Subsystem->SendConversationNative(
		ConversationHistory,
		SystemPrompt,
		FOnClaudeResponseNative::CreateSP(this, &SClaudeChatWidget::OnClaudeResponse));
}

void SClaudeChatWidget::OnClaudeResponse(const FClaudeResponse& Response)
{
	bWaitingForResponse = false;

	// Remove the "...thinking..." placeholder — it is always the last child
	if (MessageContainer.IsValid() && MessageContainer->GetChildren()->Num() > 0)
	{
		const int32 LastIdx = MessageContainer->GetChildren()->Num() - 1;
		MessageContainer->RemoveSlot(MessageContainer->GetChildren()->GetChildAt(LastIdx));
	}

	if (Response.bSuccess)
	{
		AppendMessage(TEXT("Claude"), Response.Content, AssistantColor);

		FClaudeMessage AssistantMsg;
		AssistantMsg.Role = EClaudeRole::Assistant;
		AssistantMsg.Content = Response.Content;
		ConversationHistory.Add(AssistantMsg);
	}
	else
	{
		AppendMessage(TEXT("Error"), Response.ErrorMessage, FLinearColor::Red);
	}
}

void SClaudeChatWidget::AppendMessage(const FString& Speaker, const FString& Text, const FLinearColor& Color)
{
	if (!MessageContainer.IsValid())
	{
		return;
	}

	MessageContainer->AddSlot()
	.AutoHeight()
	.Padding(4.0f, 2.0f)
	[
		SNew(SVerticalBox)
		+ SVerticalBox::Slot()
		.AutoHeight()
		[
			SNew(STextBlock)
			.Text(FText::FromString(FString::Printf(TEXT("[%s]"), *Speaker)))
			.ColorAndOpacity(Color)
			.Font(FCoreStyle::GetDefaultFontStyle("Bold", 9))
		]
		+ SVerticalBox::Slot()
		.AutoHeight()
		[
			SNew(STextBlock)
			.Text(FText::FromString(Text))
			.AutoWrapText(true)
		]
	];

	if (ScrollBox.IsValid())
	{
		ScrollBox->ScrollToEnd();
	}
}

bool SClaudeChatWidget::CanSend() const
{
	return !bWaitingForResponse;
}

#undef LOCTEXT_NAMESPACE
