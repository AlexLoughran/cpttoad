#include "CT_GASAttributeSyncSubsystem.h"
#include "AbilitySystemComponent.h"


DEFINE_LOG_CATEGORY_STATIC(LogAttributeSubsystem, Log, All);

void UCT_GASAttributeSyncSubsystem::SaveAttributes(UAbilitySystemComponent* ASC)
{
	if (!ASC)
	{
		return;
	}

	Saved.AttributeValues.Empty();

	for (const UAttributeSet* AttributeSet : ASC->GetSpawnedAttributes())
	{
		if (!ASC)
		{
			return;
		}
		// Extract all attributes from this set
		for (TFieldIterator<FProperty> It(AttributeSet->GetClass()); It; ++It)
		{
			FProperty* Prop = *It;
			
			// ---------- Handle Attribute as Struct (e.g., FGameplayAttributeData) ----------
			if (FStructProperty* StructProp = CastField<FStructProperty>(Prop))
			{
				// GAS attributes use FGameplayAttributeData
				if (StructProp->Struct == FGameplayAttributeData::StaticStruct())
				{
					// Cast the struct and extract its float value
					FGameplayAttributeData* Data = (FGameplayAttributeData*) StructProp->ContainerPtrToValuePtr<void>(AttributeSet);
					float Value = Data->GetCurrentValue();

					FGameplayAttribute Attribute(Prop);
					Saved.AttributeValues.Add(Attribute, Value);
				}
			}
		}
	}
}

void UCT_GASAttributeSyncSubsystem::RestoreAttributes(UAbilitySystemComponent* ASC)
{
	if (!ASC)
	{
		UE_LOG(LogAttributeSubsystem, Warning, TEXT("RestoreAttributes: ASC is NULL"));
		return;
	}
	UE_LOG(LogAttributeSubsystem, Log, TEXT("---- Restoring Attributes ----"));
	for (const auto& Pair : Saved.AttributeValues)
	{
		// Set base + current values
		ASC->SetNumericAttributeBase(Pair.Key, Pair.Value);
	}
}
