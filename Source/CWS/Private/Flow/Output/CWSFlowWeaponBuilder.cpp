#include "Flow/Output/CWSFlowWeaponBuilder.h"

#include "Flow/CWSFlowGridComponent.h"

/**
 * Creates projectile specification from end nodes of the given grid component. 
 * @param Grid Grid component where blocks are placed
 * @param OutSpecs Array of projectile specifications to fill
 * @return True if successful
 */
bool CWSFlowWeaponBuilder::BuildProjectileSpecs(
	const UCWSFlowGridComponent& Grid,
	TArray<FCWSProjectileSpec>& OutSpecs
)
{
	OutSpecs.Reset();

	TArray<FCWSProjectileSpec> Specs;
	
	TMap<FGuid, TArray<FGuid>> InGroups;
	Grid.GetEndpointGroups(InGroups);
	FIntPoint GridSize = Grid.GetGridSize();

	FVector2D AimOrigin = FVector2D((GridSize.X - 1) * 0.5, 0.0f);

	// Find the aim direction of every end node
	for (const TPair<FGuid, TArray<FGuid>>& Pair : InGroups)
	{
		FCWSFlow Flow;
		if (!Grid.TryGetElementFlow(Pair.Key, Flow) || Pair.Value.IsEmpty())
		{
			return false;
		}
		if (Flow.Amount <= 0)
		{
			continue;
		}

		FVector2D NodeAveragePoint = FVector2D::ZeroVector;

		// Find the average position of every merged block
		for (const FGuid& SubNodeId : Pair.Value)
		{
			FCWSFlowElementInstance Instance;
			if (!Grid.TryGetInstanceById(SubNodeId, Instance)
				|| !Instance.bIsPlaced
				|| Instance.PlacedCells.IsEmpty())
			{
				return false;
			}

			FVector2D SubNodeAveragePosition = FVector2D::ZeroVector;

			// Find the average position of every primary node
			for (const FIntPoint& SubCell : Instance.PlacedCells)
			{
				SubNodeAveragePosition += FVector2D(SubCell.X, SubCell.Y);
			}
			SubNodeAveragePosition /= Instance.PlacedCells.Num();
			
			NodeAveragePoint += SubNodeAveragePosition;
		}
		
		NodeAveragePoint /= Pair.Value.Num();

		FVector2D Direction = NodeAveragePoint - AimOrigin;

		FCWSProjectileSpec ProjectileSpec;
		ProjectileSpec.AimOffsetDegrees = Direction.IsNearlyZero()
			? 0.0f
			: FMath::RadiansToDegrees(FMath::Atan2(Direction.X, Direction.Y));
		ProjectileSpec.Flow = Flow;

		Specs.Add(ProjectileSpec);
	}

	OutSpecs = MoveTemp(Specs);

	return true;
}
