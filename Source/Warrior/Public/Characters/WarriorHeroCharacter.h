// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/WarriorBaseCharacter.h"
#include "WarriorHeroCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UDataAsset_InputConfig;
struct FInputActionValue;
/**
 * 
 */
UCLASS()                                                               // 反射宏，告诉 UHT 这是一个 UObject 类，支持垃圾回收、蓝图可见、序列化等能力
class WARRIOR_API AWarriorHeroCharacter : public AWarriorBaseCharacter // WARRIOR_API：DLL 导出宏，保证其他模块也能引用这个类
{
	GENERATED_BODY()                                                   // 注入引擎自动生成的反射代码，UCLASS 类必须有，且放在类内最前面区域

public:
	AWarriorHeroCharacter();

protected:                                                             // 受保护成员：本类和派生类能访问，类外部不可见，重写生命周期函数常用它
	//~ Begin APawn Interface.
	virtual void PossessedBy(AController* NewController) override;
	//~ End APawn Interface

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;                                 // virtual 虚函数重写；override 让编译器检查是否真的覆盖了基类方法，签名写错会直接报错

private:

#pragma region Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
#pragma endregion

#pragma region Inputs

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData", meta = (AllowPrivateAccess = "true"))
	UDataAsset_InputConfig* InputConfigDataAsset;

	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_Look(const FInputActionValue& InputActionValue);
#pragma endregion

};
