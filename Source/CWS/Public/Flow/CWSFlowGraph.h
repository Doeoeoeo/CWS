// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CWSPipeTypes.h"
#include "CoreMinimal.h"
#include "CWSFlowTimeline.h"
#include "Flow/CWSFlow.h"
#include "Flow/CWSResolvedPipe.h"
#include "Containers/Deque.h"
#include "Modifiers/CWSFlowModifier.h"

struct FCWSFlowNode;


// FLow graph structs
struct FCWSFlowEdge
{
	// FGUID points to the other node
	TMap<FGuid, FGuid> Nodes;

	FCWSResolvedPipe FirstPipe;
	FCWSResolvedPipe SecondPipe;
	
	uint8 NumberOfDirections = 0;

	// Any potential stats of the connection
	bool bVisited = false;
};

struct FCWSFlowNode
{
	FGuid NodeId;
	TSet<int32> OutgoingEdges;
	
	int32 NumberOfOutgoingEdges = 0;

	TArray<TWeakObjectPtr<UCWSFlowModifier>> Modifiers;

	void ApplyModifiers(FCWSFlow& Flow) const;
	
	FCWSFlowNode MergeWith(const FCWSFlowNode& Other, const int32 EdgeId) const
	{
		FCWSFlowNode Result;
		Result.NodeId = FGuid::NewGuid();
		Result.OutgoingEdges.Reserve(OutgoingEdges.Num() + Other.OutgoingEdges.Num());
		Result.OutgoingEdges.Append(OutgoingEdges);
		Result.OutgoingEdges.Append(Other.OutgoingEdges);
		Result.OutgoingEdges.Remove(EdgeId);
		Result.NumberOfOutgoingEdges = NumberOfOutgoingEdges + Other.NumberOfOutgoingEdges - 2;
		Result.Modifiers = Modifiers;
		// TODO Define merge Order
		Result.Modifiers.Append(Other.Modifiers);
		
		return Result;	
	}

	
	FCWSFlowNode Consume(const FCWSFlowNode& Other, const int32 EdgeId)
	{
		OutgoingEdges.Append(Other.OutgoingEdges);
		OutgoingEdges.Remove(EdgeId);
		NumberOfOutgoingEdges += Other.NumberOfOutgoingEdges - 2;

		return *this;
	}

	void RemoveInternalEdge(const int32 EdgeId, int32 NEdgesToRemove)
	{
		OutgoingEdges.Remove(EdgeId);
		NumberOfOutgoingEdges -= NEdgesToRemove;
	}
};

// FLow calculation structs
struct FCWSFlowDependancy
{
	FGuid SourceNodeId;
	int32 EdgeIndex = INDEX_NONE;
};

enum class ECWSFlowVisitState : uint8
{
	Visited,
	Processing,
	Entrypoint
};

class CWS_API CWSFlowGraph
{
public:
	CWSFlowGraph();
	
	bool AddNode(
		FGuid NodeId,
		const TArray<TObjectPtr<UCWSFlowModifier>>& InModifiers,
		bool bIsRoot
	);
	bool AddEdge(
		FGuid SourceId,
		FGuid TargetId,
		float EdgeWeight,
		ECWSPipeType SourceType,
		ECWSPipeType TargetType,
		ECWSPipeDirection SourceDirection,
		ECWSPipeDirection TargetDirection,
		const FCWSResolvedPipe& InFirstPipe,
		const FCWSResolvedPipe& InSecondPipe
	);
	void Reset();
	int32 GetNodeCount() const;
	int32 GetEdgeCount() const;
	int32 GetOutgoingEdgesCount(const FGuid& NodeId) const;

	bool ConstructFlowGraph();
	bool ComputeFlow();
	bool TraverseNode(
		const FCWSFlowNode* Node,
		TDeque<FGuid>& NextProcessingQueue, TSet<FGuid>& VisitedNodes, TMap<int32, FGuid>& Connections, TArray<int32>&
		EdgeConflicts, const TSet<int32>& UsedEdges
	);
	void FinalizeBuild();

	TArray<FCWSFlow> GetEndPointFlows() const;

	bool TryGetNodeFlow(const FGuid& NodeId, FCWSFlow& OutNodeFlow) const;

	const TArray<FCWSFlowTimelineStep>& GetTimelineSteps() const;
	
	void LogComputedFlows() const;

	void GetEndpointInstanceGroups(
		TMap<FGuid, TArray<FGuid>>& OutGroups
	) const;
private:
	static bool CanReceiveFlow(ECWSPipeType Type)
	{
		return (Type == ECWSPipeType::Input) || (Type == ECWSPipeType::Bidirectional);
	}

	static bool CanSendFlow(ECWSPipeType Type)
	{
		return (Type == ECWSPipeType::Output) || (Type == ECWSPipeType::Bidirectional);
	}

	void MergeNodes(
		FGuid Node1Id,
		FGuid Node2Id,
		int32 EdgeId
	);

	void FindEndpoints();
	
	FGuid ResolveCannonicalId(const FGuid& NodeId);
	
	void ResetGraphState();
	void ResetFlowState();
	
	TMap<FGuid, FCWSFlowNode> Nodes;
	TMap<FGuid, FCWSFlowNode> NodesBackup;
	TArray<FCWSFlowEdge> Edges;

	TArray<FGuid> RootNodes;
	TArray<FGuid> EndNodes;

	TMap<FGuid, TArray<FCWSFlowDependancy>> TraversalMap;
	TMap<FGuid, FGuid> CannonicalIds;
	TMap<FGuid, FCWSFlow> NodeFlows;

	// Animation structure
	TArray<FCWSFlowTimelineStep> TimelineSteps;

	
	
};
