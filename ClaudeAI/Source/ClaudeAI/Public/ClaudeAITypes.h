#pragma once

#include "CoreMinimal.h"
#include "ClaudeAITypes.generated.h"

UENUM(BlueprintType)
enum class EClaudeRole : uint8
{
	User    UMETA(DisplayName = "User"),
	Assistant UMETA(DisplayName = "Assistant"),
};

USTRUCT(BlueprintType)
struct CLAUDEAI_API FClaudeMessage
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Claude AI")
	EClaudeRole Role = EClaudeRole::User;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Claude AI")
	FString Content;
};

USTRUCT(BlueprintType)
struct CLAUDEAI_API FClaudeResponse
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Claude AI")
	bool bSuccess = false;

	UPROPERTY(BlueprintReadOnly, Category = "Claude AI")
	FString Content;

	UPROPERTY(BlueprintReadOnly, Category = "Claude AI")
	FString ErrorMessage;

	UPROPERTY(BlueprintReadOnly, Category = "Claude AI")
	int32 InputTokens = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Claude AI")
	int32 OutputTokens = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnClaudeResponse, const FClaudeResponse&, Response);
DECLARE_DELEGATE_OneParam(FOnClaudeResponseNative, const FClaudeResponse&);
