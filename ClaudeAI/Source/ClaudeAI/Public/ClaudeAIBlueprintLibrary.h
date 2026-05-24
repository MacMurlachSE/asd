#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ClaudeAITypes.h"
#include "ClaudeAIBlueprintLibrary.generated.h"

/**
 * Blueprint-callable helpers for constructing Claude API requests.
 */
UCLASS()
class CLAUDEAI_API UClaudeAIBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Create a user message struct. */
	UFUNCTION(BlueprintPure, Category = "Claude AI")
	static FClaudeMessage MakeUserMessage(const FString& Content);

	/** Create an assistant message struct (for multi-turn context). */
	UFUNCTION(BlueprintPure, Category = "Claude AI")
	static FClaudeMessage MakeAssistantMessage(const FString& Content);

	/** Returns true if the response represents a successful API call. */
	UFUNCTION(BlueprintPure, Category = "Claude AI")
	static bool IsResponseSuccess(const FClaudeResponse& Response);

	/** Convenience: get the text content from a response. */
	UFUNCTION(BlueprintPure, Category = "Claude AI")
	static FString GetResponseText(const FClaudeResponse& Response);
};
