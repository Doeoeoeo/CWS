#pragma once

#include "CoreMinimal.h"
#include "Flow/CWSFlow.h"
#include "CWSProjectileSpec.generated.h"

USTRUCT(BlueprintType)
struct FCWSProjectileSpec
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	float AimOffsetDegrees = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	FCWSFlow Flow;
};
