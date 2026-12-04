#pragma once

#include "CoreMinimal.h"
#include "Flow/CWSFlow.h"
#include "UObject/NoExportTypes.h"
#include "CWSFlowModifier.generated.h"

UCLASS(Abstract, EditInlineNew, DefaultToInstanced)
class CWS_API UCWSFlowModifier : public UObject
{
	GENERATED_BODY()

public:
	virtual void Apply(FCWSFlow& Flow) const {}
};

UCLASS()
class CWS_API UCWSMultiplyFlowModifier : public UCWSFlowModifier
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Flow", meta = (ClampMin = "0.0"))
	float Multiplier = 1.0f;

	void Apply(FCWSFlow& Flow) const override
	{
		Flow.Amount *= Multiplier;
	}
};
