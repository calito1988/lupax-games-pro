#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "LupaxCityCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class LUPAXCITY_API ALupaxCityCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ALupaxCityCharacter();

protected:
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void JumpPressed();
    void JumpReleased();
    void StartSprint();
    void StopSprint();
    void TryEnterVehicle();

private:
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "100.0"))
    float WalkSpeed = 420.f;

    UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "100.0"))
    float SprintSpeed = 680.f;
};