// @tranp.meta: {"version":"0.9.25","module":{"hash":"f7c08cbff93f802f66cdf3b7f358f7aa","path":"App.Main.Example.Reflection.ExampleReflectionTypeCheck"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflections.h"
#include "CoreMinimal.h"
#include "ExampleReflectionTypeCheck.generated.h"
// #include "tranp/app/compatible/python/embed.h"
/** UExampleReflectionTypeCheckA */
UCLASS()
class FDEVTEST_API UExampleReflectionTypeCheckA : public UObject {
	GENERATED_BODY()

};
/** UExampleReflectionTypeCheckB */
UCLASS()
class FDEVTEST_API UExampleReflectionTypeCheckB : public UExampleReflectionTypeCheckA {
	GENERATED_BODY()

};
/** UExampleReflectionTypeCheckC */
UCLASS()
class FDEVTEST_API UExampleReflectionTypeCheckC : public UObject {
	GENERATED_BODY()

};
/** ExampleReflectionTypeCheck */
class ExampleReflectionTypeCheck {
	public:
	/** run */
	static void run() {
		// インスタンスの準備
		UExampleReflectionTypeCheckA* a = NewObject<UExampleReflectionTypeCheckA>();
		UExampleReflectionTypeCheckB* b = NewObject<UExampleReflectionTypeCheckB>();
		UExampleReflectionTypeCheckC* c = NewObject<UExampleReflectionTypeCheckC>();
		TSharedPtr<FDevReflectionObject, ESPMode::NotThreadSafe> a_ref = FDevReflections::from_object(a);
		TSharedPtr<FDevReflectionObject, ESPMode::NotThreadSafe> b_ref = FDevReflections::from_object(b);
		TSharedPtr<FDevReflectionObject, ESPMode::NotThreadSafe> c_ref = FDevReflections::from_object(c);
		// クラスの関連を検証
		check(b_ref->is_a(FDevAtoms::from_type(a->GetClass())));
		check(b_ref->is_a(FDevAtoms::from_type(b->GetClass())));
		check(!b_ref->is_a(FDevAtoms::from_type(c->GetClass())));
		// インスタンス同士の型を検証
		check(!b_ref->is_same((a_ref).Get()));
		check(b_ref->is_same((b_ref).Get()));
		check(!b_ref->is_same((c_ref).Get()));
	}
};
