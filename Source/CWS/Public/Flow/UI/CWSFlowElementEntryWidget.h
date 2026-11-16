// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Flow/CWSFlowElementInstance.h"
#include "Flow/UI/CWSFlowElementWidget.h"
#include "Components/SizeBox.h"
#include "Flow/CWSResolvedPipe.h"
#include "CWSFlowElementEntryWidget.generated.h"

class UButton;
class UCWSFlowElementDefinition;
class UCWSFlowElementWidget;
class USizeBox;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FCWSFlowElementEntrySelectedSignature,
	FGuid,
	InstanceId
);

UCLASS(Abstract, Blueprintable)
class CWS_API UCWSFlowElementEntryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void InitializeEntry(const FCWSFlowElementInstance& InInstance, const TArray<FCWSResolvedPipe>& InResolvedPipes, float InPreviewCellSize
	);

	UPROPERTY(
		BlueprintAssignable,
		Category = "Flow Entry"
	)
	FCWSFlowElementEntrySelectedSignature OnSelected;

	UFUNCTION()
	void SetSelected(bool bNewSelected);

	UFUNCTION()
	FGuid GetInstanceId() const;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UPROPERTY(
		BlueprintReadOnly,
		Category = "Flow Entry"
	)
	FGuid InstanceId;

	UPROPERTY(
		BlueprintReadOnly,
		Category = "Flow Entry"
	)
	TObjectPtr<UCWSFlowElementDefinition> Definition;

	UPROPERTY(BlueprintReadOnly)
	bool bIsSelected = false;

	UFUNCTION(
		BlueprintImplementableEvent,
		Category="Flow Entry"
	)
	void RefreshEntryVisuals();

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SelectButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCWSFlowElementWidget> ElementPreview;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USizeBox> PreviewSizeBox;

	UFUNCTION()
	void HandleSelected();
};
