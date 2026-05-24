#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "ClaudeAISettings.generated.h"

UCLASS(config = ClaudeAI, defaultconfig, meta = (DisplayName = "Claude AI"))
class CLAUDEAI_API UClaudeAISettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UClaudeAISettings();

	UPROPERTY(config, EditAnywhere, Category = "API", meta = (DisplayName = "API Key"))
	FString ApiKey;

	UPROPERTY(config, EditAnywhere, Category = "API", meta = (DisplayName = "Model"))
	FString Model = TEXT("claude-sonnet-4-6");

	UPROPERTY(config, EditAnywhere, Category = "API", meta = (DisplayName = "Max Tokens", ClampMin = "1", ClampMax = "8192"))
	int32 MaxTokens = 1024;

	UPROPERTY(config, EditAnywhere, Category = "API", meta = (DisplayName = "API Endpoint URL"))
	FString ApiEndpoint = TEXT("https://api.anthropic.com/v1/messages");

	UPROPERTY(config, EditAnywhere, Category = "API", meta = (DisplayName = "Anthropic API Version"))
	FString AnthropicVersion = TEXT("2023-06-01");

	virtual FName GetCategoryName() const override { return TEXT("Plugins"); }
};
