#include "LupaxCityGameMode.h"
#include "LupaxCityCharacter.h"
#include "LupaxCityCityGenerator.h"
#include "Engine/World.h"

ALupaxCityGameMode::ALupaxCityGameMode()
{
    DefaultPawnClass = ALupaxCityCharacter::StaticClass();
}

void ALupaxCityGameMode::BeginPlay()
{
    Super::BeginPlay();

    if (UWorld* World = GetWorld())
    {
        World->SpawnActor<ALupaxCityCityGenerator>(
            ALupaxCityCityGenerator::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator
        );
    }
}