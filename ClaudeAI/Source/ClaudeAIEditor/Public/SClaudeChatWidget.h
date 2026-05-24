#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "ClaudeAITypes.h"

class SScrollBox;
class SEditableTextBox;
class UClaudeAISubsystem;

/**
 * In-editor Slate widget that provides a chat interface with Claude.
 * Opened via Window → Claude AI Chat.
 */
class CLAUDEAIEDITOR_API SClaudeChatWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SClaudeChatWidget) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	FReply OnSendClicked();
	FReply OnClearClicked();
	void SendCurrentInput();
	void AppendMessage(const FString& Speaker, const FString& Text, const FLinearColor& Color);
	void OnClaudeResponse(const FClaudeResponse& Response);
	bool CanSend() const;

	TSharedPtr<SScrollBox> ScrollBox;
	TSharedPtr<SEditableTextBox> InputBox;
	TSharedPtr<SVerticalBox> MessageContainer;

	TArray<FClaudeMessage> ConversationHistory;
	bool bWaitingForResponse = false;

	static const FLinearColor UserColor;
	static const FLinearColor AssistantColor;
	static const FLinearColor SystemColor;
};
