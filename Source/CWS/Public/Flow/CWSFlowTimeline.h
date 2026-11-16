#pragma once

#include "CoreMinimal.h"
#include "Flow/CWSResolvedPipe.h"
#include "Flow/CWSFlow.h"
#include "CWSFlowTimeline.generated.h"


USTRUCT(BlueprintType)
struct FCWSFlowTransition
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	FCWSResolvedPipe SourcePipe;

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	FCWSResolvedPipe TargetPipe;

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	FCWSFlow Flow;
};

USTRUCT(BlueprintType)
struct FCWSFlowConflictConnection
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	FCWSResolvedPipe FirstPipe;

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	FCWSResolvedPipe SecondPipe;
};

USTRUCT(BlueprintType)
struct FCWSFlowMergeEvent
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	TArray<FCWSFlowConflictConnection> Connections;

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	TArray<FGuid> ParticipantInstanceIds;
};

USTRUCT(BlueprintType)
struct FCWSFlowPipeState
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	FCWSResolvedPipe Pipe;

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	FCWSFlow Flow;
};

USTRUCT(BlueprintType)
struct FCWSFlowElementInstruction
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	FGuid InstanceId;

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	TArray<FCWSFlowPipeState> IncomingPipes;

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	TArray<FCWSFlowPipeState> OutgoingPipes;
};

USTRUCT(BlueprintType)
struct FCWSFlowTimelineStep
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	int32 DistanceFromRoot = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	TArray<FCWSFlowElementInstruction> ElementInstructions;

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	TArray<FCWSFlowTransition> OutgoingTransitions;

	UPROPERTY(BlueprintReadOnly, Category = "Flow|Timeline")
	TArray<FCWSFlowMergeEvent> MergeEvents;
};