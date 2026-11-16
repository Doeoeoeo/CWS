#pragma once

#include "CoreMinimal.h"
#include "CWSFlow.generated.h"

USTRUCT(BlueprintType)
struct FCWSFlow
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Flow")
	float Amount = 0;

	FCWSFlow& operator+=(const FCWSFlow& Other)
	{
		Amount += Other.Amount;

		return *this;
	}
	
	FCWSFlow operator+(const FCWSFlow& Other) const
	{
		FCWSFlow Result = *this;
		Result.Amount += Other.Amount;

		return Result;
	}

	FCWSFlow operator/(int32 Divider) const
	{
		FCWSFlow Result = *this;
		Result.Amount /= Divider;

		return Result;
	}
	
	FCWSFlow& operator/=(int32 Divider)
	{
		Amount /= Divider;
		
		return *this;
	}
};