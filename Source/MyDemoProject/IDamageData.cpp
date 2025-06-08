// Fill out your copyright notice in the Description page of Project Settings.


#include "IDamageData.h"

// Add default functionality here for any IIDamageData functions that are not pure virtual.

float IIDamageData::GetDamageAmount_Implementation()
{
    return 0.0f;
}

AActor* IIDamageData::GetDamageCauser_Implementation()
{
    return nullptr;
}
