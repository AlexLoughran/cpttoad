// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_AttributeSet.h"

void UCT_AttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	//You can add functionality here to change the nature of how ALL attribute values are adjusted
	//Any specific changes to specific attribute will need to be defined in the other Attribute Sets
}

