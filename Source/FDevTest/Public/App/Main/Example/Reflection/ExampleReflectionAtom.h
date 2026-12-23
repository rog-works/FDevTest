// @tranp.meta: {"version":"0.9.26","module":{"hash":"aeca649e60995f0805b9c65a9f570c7b","path":"App.Main.Example.Reflection.ExampleReflectionAtom"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "ExampleReflectionAtom.generated.h"
// #include "typing.h"
// #include "tranp/app/compatible/python/embed.h"
/** FExampleReflectionAtomData */
USTRUCT()
struct FDEVTEST_API FExampleReflectionAtomData {
	GENERATED_BODY()
	public: UPROPERTY() FString name;
	public:
	/** __init__ */
	FExampleReflectionAtomData() : name("") {}
};
/** UExampleReflectionAtomClass */
UCLASS()
class FDEVTEST_API UExampleReflectionAtomClass : public UObject {
	GENERATED_BODY()
	public: UPROPERTY() FExampleReflectionAtomData data;
	public:
	/** __init__ */
	UExampleReflectionAtomClass() : UObject(), data() {}
	public:
	/** method */
	UFUNCTION()
	void method() {}
};
/** ExampleReflectionAtom */
class ExampleReflectionAtom {
	public:
	/** run */
	static void run() {
		// タイプを取得 ※Atomsは暗黙的不変型を返すため、ローカル変数に展開する場合は型を明示
		const FDevAtom& atom_type = FDevAtoms::from_type(FExampleReflectionAtomData::StaticStruct());
		const FDevAtom& atom_class = FDevAtoms::from_type(UExampleReflectionAtomClass::StaticClass());
		// メソッドを取得
		const FDevAtom& atom_func = atom_class.method_of("method");
		// プロパティーを取得
		const FDevAtom& atom_prop = atom_class.under_of(FDevAtom::Contexts::Unders, "data").under_of(FDevAtom::Contexts::Unders, "name");
		// プロパティーを列挙
		for (auto index = 0; index < atom_class.length(FDevAtom::Contexts::Unders); index += 1) {
			const FDevAtom& under = atom_class.under_at(FDevAtom::Contexts::Unders, index);
		}
	}
};
