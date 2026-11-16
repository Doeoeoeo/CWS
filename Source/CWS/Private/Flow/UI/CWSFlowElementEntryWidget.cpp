// Fill out your copyright notice in the Description page of Project Settings.


#include "Flow/UI/CWSFlowElementEntryWidget.h"

#include "Components/Button.h"
#include "Flow/CWSFlowElementInstance.h"
#include "Flow/CWSResolvedPipe.h"

void UCWSFlowElementEntryWidget::InitializeEntry(
	const FCWSFlowElementInstance& InInstance,
	const TArray<FCWSResolvedPipe>& InResolvedPipes,
	float InPreviewCellSize
) {
	InstanceId = InInstance.InstanceId;
	Definition = InInstance.Definition;

	if (!IsValid(ElementPreview) ||
		!IsValid(PreviewSizeBox) ||
		InInstance.PlacedCells.IsEmpty()
	)
	{
		RefreshEntryVisuals();
		return;
	}

	int32 MinX = InInstance.PlacedCells[0].X;
	int32 MaxX = MinX;
	int32 MinY = InInstance.PlacedCells[0].Y;
	int32 MaxY = MinY;

	for (const FIntPoint& Cell : InInstance.PlacedCells)
	{
		MinX = FMath::Min(MinX, Cell.X);
		MaxX = FMath::Max(MaxX, Cell.X);
		MinY = FMath::Min(MinY, Cell.Y);
		MaxY = FMath::Max(MaxY, Cell.Y);
	}

	const int32 WidthInCells = MaxX - MinX + 1;
	const int32 HeightInCells = MaxY - MinY + 1;

	PreviewSizeBox->SetWidthOverride(WidthInCells * InPreviewCellSize);
	PreviewSizeBox->SetHeightOverride(HeightInCells * InPreviewCellSize);

	ElementPreview->SetElementInstance(
		InInstance,
		InResolvedPipes,
		InPreviewCellSize,
		false,
		0.0f
	);

	ElementPreview->SetVisibility(ESlateVisibility::HitTestInvisible);
	
	RefreshEntryVisuals();
}

void UCWSFlowElementEntryWidget::SetSelected(bool bNewSelected)
{
	if (bIsSelected == bNewSelected)
	{
		return;
	}

	bIsSelected = bNewSelected;
	RefreshEntryVisuals();
}

FGuid UCWSFlowElementEntryWidget::GetInstanceId() const
{
	return InstanceId;
}

void UCWSFlowElementEntryWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(SelectButton))
	{
		SelectButton->OnClicked.AddUniqueDynamic(
			this,
			&ThisClass::HandleSelected
		);
	}
}

void UCWSFlowElementEntryWidget::NativeDestruct()
{
	if (IsValid(SelectButton))
	{
		SelectButton->OnClicked.RemoveDynamic(
			this,
			&ThisClass::HandleSelected
		);
	}
	
	Super::NativeDestruct();
}

void UCWSFlowElementEntryWidget::HandleSelected()
{
	if (InstanceId.IsValid())
	{
		OnSelected.Broadcast(InstanceId);
	}
}
