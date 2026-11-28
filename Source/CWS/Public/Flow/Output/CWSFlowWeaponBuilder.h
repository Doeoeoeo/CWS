#pragma once

#include "CoreMinimal.h"
#include "Flow/Output/CWSProjectileSpec.h"

class UCWSFlowGridComponent;

class CWS_API CWSFlowWeaponBuilder
{
public:
	static bool BuildProjectileSpecs(
		const UCWSFlowGridComponent& Grid,
		TArray<FCWSProjectileSpec>& OutSpecs
	);	
};