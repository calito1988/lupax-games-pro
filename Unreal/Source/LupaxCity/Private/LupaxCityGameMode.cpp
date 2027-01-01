#include "LupaxCityGameMode.h"
#include "LupaxCityCharacter.h"

ALupaxCityGameMode::ALupaxCityGameMode()
{
    DefaultPawnClass = ALupaxCityCharacter::StaticClass();
}