#pragma once

#include "Engine/DataAsset.h"
#include "Flow/CWSFlowElementDefinition.h"
#include "CWSBlockCatalog.generated.h"

UCLASS(BlueprintType)
class CWS_API UCWSBlockCatalog : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blocks")
	TArray<TObjectPtr<UCWSFlowElementDefinition>> BlockDefinitions;
};
