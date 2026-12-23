// @tranp.meta: {"version":"0.9.26","module":{"hash":"a1dd0163686b00cc0d52384c18f91900","path":"App.Main.Example.Reflection.ExampleReflectionTryCatch"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Core/Core.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflections.h"
#include "ExampleReflectionTryCatch.generated.h"
// #include "typing.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/** UExampleReflectionTryCatch */
UCLASS()
class FDEVTEST_API UExampleReflectionTryCatch : public UObject {
	GENERATED_BODY()
	public: UPROPERTY() FString name;
	public:
	/** __init__ */
	UExampleReflectionTryCatch() : UObject(), name("") {}
	public:
	/** run */
	static void run() {
		UExampleReflectionTryCatch* obj = NewObject<UExampleReflectionTryCatch>();
		TSharedPtr<FDevReflectionObject, ESPMode::NotThreadSafe> obj_ref = FDevReflections::from_object(obj);
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under = obj_ref->under_of("name");
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> value = FDevReflections::new_int(0);
		try {
			// 代入する値に互換性がないためエラーが発生
			under->assign((value).Get());
		} catch (const CoreError& e) {
			log_error("[#error] [UExampleReflectionTryCatch::run]: %s", *e.message());
		}
	}
};
