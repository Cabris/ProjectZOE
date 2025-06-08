// Fill out your copyright notice in the Description page of Project Settings.


#include "UserWidgetBase.h"
#include <Kismet/GameplayStatics.h>
#include <Components/SizeBox.h>

void UUserWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
	// 初始化 UI 池
	for (int32 i = 0; i < PoolSize; i++)
	{
		UUserWidget* NewMarker = CreateWidget<UUserWidget>(GetWorld(), LockOnWidgetClass);
		NewMarker->AddToViewport();
		NewMarker->SetVisibility(ESlateVisibility::Collapsed); // 預設隱藏
		NewMarker->SetPositionInViewport(FVector2D(9999, 9999));
		WidgetPool.Add(NewMarker);
	}
	MainLockOnWidget = CreateWidget<UUserWidget>(GetWorld(), MainLockOnWidgetClass);
	MainLockOnWidget->SetVisibility(ESlateVisibility::Collapsed);
	MainLockOnWidget->SetPositionInViewport(FVector2D(9999, 9999));
	MainLockOnWidget->AddToViewport();

}

UUserWidget* UUserWidgetBase::GetMarkerFromPool()
{
	for (UUserWidget* Marker : WidgetPool)
	{
		if (!Marker->IsVisible()) // 找到未使用的 UI
		{
			Marker->SetVisibility(ESlateVisibility::Visible);
			OnLockOnWidgetVisibilityChanged(Marker, ESlateVisibility::Visible);
			return Marker;
		}
	}

	// 若池內 UI 不足，動態新增
	UUserWidget* NewMarker = CreateWidget<UUserWidget>(GetWorld(), LockOnWidgetClass);
	NewMarker->AddToViewport();
	NewMarker->SetPositionInViewport(FVector2D(9999, 9999));
	WidgetPool.Add(NewMarker);
	OnLockOnWidgetVisibilityChanged(NewMarker, ESlateVisibility::Visible);
	return NewMarker;
}

void UUserWidgetBase::ReturnMarkerToPool(UUserWidget* Marker)
{
	//Marker->SetVisibility(ESlateVisibility::Collapsed);
	OnLockOnWidgetVisibilityChanged(Marker, ESlateVisibility::Collapsed);
}


void UUserWidgetBase::AddLockOnTargets(TArray<AActor*> Targets)
{
	for (AActor* Target : Targets) {
		if (ActiveMarkers.Contains(Target))
			continue; // 避免重複標記
		UUserWidget* Marker = GetMarkerFromPool();
		ActiveMarkers.Add(Target, Marker);
	}
}

void UUserWidgetBase::RemoveLockOnTargets(TArray<AActor*> Targets)
{
	for (AActor* Target : Targets) {
		if (ActiveMarkers.Contains(Target))
		{
			WillRemoveTarget.Add(Target);
		}
	}
}

void UUserWidgetBase::SetMainLockOnTarget(AActor* Target)
{
	MainLockOnTarget = Target;
	if (MainLockOnTarget)
	{
		//MainLockOnWidget->SetVisibility(ESlateVisibility::Visible);
		OnMainLockOnWidgetHasTarget(MainLockOnWidget, true);
	}
	else {
		//MainLockOnWidget->SetVisibility(ESlateVisibility::Collapsed);
		OnMainLockOnWidgetHasTarget(MainLockOnWidget, false);
	}
}

void UUserWidgetBase::RemoveAllLockOnTarget()
{
	for (const auto& Pair : ActiveMarkers)
	{
		UUserWidget* Marker = Pair.Value;
		ReturnMarkerToPool(Marker);
	}
	ActiveMarkers.Empty();
	WillRemoveTarget.Empty();
}

UUserWidget* UUserWidgetBase::GetMainLockOnWidget()
{
	return MainLockOnWidget;
}

void UUserWidgetBase::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PlayerController)
		return;

	TArray<AActor*> keys;
	ActiveMarkers.GetKeys(keys);
	for (AActor* key : keys) {
		auto Target = key;
		auto Marker = ActiveMarkers[key];
		if (Target->IsPendingKillPending() || !IsValid(Target)) {
			WillRemoveTarget.Add(Target);
			continue;
		}
		FVector2D ScreenPosition;
		if (PlayerController->ProjectWorldLocationToScreen(Target->GetActorLocation(), ScreenPosition))
		{
			USizeBox* SizeBox = Cast<USizeBox>(Marker->GetRootWidget());
			FVector2D WidgetSize;
			if (SizeBox)
			{
				float Width = SizeBox->GetWidthOverride();
				float Height = SizeBox->GetHeightOverride();
				WidgetSize = FVector2D(Width, Height);
			}
			FVector2D CenteredPosition = ScreenPosition - (WidgetSize * 0.5f);

			Marker->SetPositionInViewport(CenteredPosition);
		}
	}


	USizeBox* SizeBox = Cast<USizeBox>(MainLockOnWidget->GetRootWidget());
	FVector2D WidgetSize= FVector2D(0,0);
	if (SizeBox)
	{
		float Width = SizeBox->GetWidthOverride();
		float Height = SizeBox->GetHeightOverride();
		WidgetSize = FVector2D(Width, Height);
		//UE_LOG(LogTemp, Warning, TEXT("USizeBox USizeBox: %f, %f"), Width, Height);
	}

	FVector2D CenteredPosition;
	int vpW, vpH;
	PlayerController->GetViewportSize(vpW, vpH);
	CenteredPosition = FVector2D(vpW / 2, vpH / 2) - (WidgetSize * 0.5f);
	//MainLockOnWidget->SetPositionInViewport(CenteredPosition);
	NewMainLockOnWidgetViewportPosition = CenteredPosition;

	if (MainLockOnTarget)
	{
		FVector2D ScreenPosition;
		if (PlayerController->ProjectWorldLocationToScreen(MainLockOnTarget->GetActorLocation(), ScreenPosition))
		{
			FVector2D targetPosition = ScreenPosition - (WidgetSize * 0.5f);
			//MainLockOnWidget->SetPositionInViewport(CenteredPosition);
			NewMainLockOnWidgetViewportPosition = targetPosition;
		}
	}

	MainLockOnWidgetViewportPosition = FMath::Lerp(
		MainLockOnWidgetViewportPosition, 
		NewMainLockOnWidgetViewportPosition, 0.25f);

	MainLockOnWidget->SetPositionInViewport(MainLockOnWidgetViewportPosition);

	for (const auto target : WillRemoveTarget) {
		auto hasValue = ActiveMarkers.Find(target);
		if (hasValue) {
			UUserWidget* Marker = ActiveMarkers[target];
			if (Marker) {
				ReturnMarkerToPool(Marker);
				ActiveMarkers.Remove(target);
			}
		}
	}
	WillRemoveTarget.Empty();
}