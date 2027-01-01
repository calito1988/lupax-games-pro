#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "LupaxCityGameMode.generated.h"

UCLASS()
class LUPAXCITY_API ALupaxCityGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ALupaxCityGameMode();

protected:
    virtual void BeginPlay() override;
};