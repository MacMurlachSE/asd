#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ClaudeAITypes.h"
#include "Http.h"
#include "ClaudeAISubsystem.generated.h"

/**
 * Game instance subsystem that manages Claude AI API communication.
 * Access via UGameInstance::GetSubsystem<UClaudeAISubsystem>().
 */
UCLASS()
class CLAUDEAI_API UClaudeAISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/**
	 * Send a single message to Claude and receive a response asynchronously.
	 * @param UserMessage  The text prompt to send.
	 * @param SystemPrompt Optional system prompt to set context/persona.
	 * @param OnResponse   Callback fired with the API response.
	 */
	UFUNCTION(BlueprintCallable, Category = "Claude AI", meta = (AutoCreateRefTerm = "SystemPrompt"))
	void SendMessage(const FString& UserMessage, const FString& SystemPrompt, const FOnClaudeResponse& OnResponse);

	/**
	 * Send a multi-turn conversation to Claude.
	 * @param Messages     Ordered list of conversation turns.
	 * @param SystemPrompt Optional system prompt.
	 * @param OnResponse   Callback fired with the API response.
	 */
	UFUNCTION(BlueprintCallable, Category = "Claude AI", meta = (AutoCreateRefTerm = "SystemPrompt"))
	void SendConversation(const TArray<FClaudeMessage>& Messages, const FString& SystemPrompt, const FOnClaudeResponse& OnResponse);

	/** Native (C++) version of SendMessage. */
	void SendMessageNative(const FString& UserMessage, const FString& SystemPrompt, FOnClaudeResponseNative OnResponse);

	/** Native (C++) version of SendConversation. */
	void SendConversationNative(const TArray<FClaudeMessage>& Messages, const FString& SystemPrompt, FOnClaudeResponseNative OnResponse);

private:
	void MakeRequest(const TSharedRef<FJsonObject>& RequestBody, FOnClaudeResponseNative OnResponse);
	void OnResponseReceived(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful, FOnClaudeResponseNative OnResponse);

	FString GetApiKey() const;
	FString RoleToString(EClaudeRole Role) const;
};
