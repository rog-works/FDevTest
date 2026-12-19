// @tranp.meta: {"version":"0.9.25","module":{"hash":"ce10f40e4b30aa78a9ddc2316290f896","path":"App.Main.Example.Reflection.ExampleReflectionEntity"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflections.h"
/** ExampleReflectionEntity */
class ExampleReflectionEntity {
	public:
	/** run */
	static void run() {
		// スカラー
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> bool_ref = FDevReflections::new_bool(true);
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> int_ref = FDevReflections::new_int(1);
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> float_ref = FDevReflections::new_float(1.1f);
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> str_ref = FDevReflections::new_string("a");
		// 配列(Json) ※リフレクション上は構造体型として扱われる
		TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> arr_entry = FFDevJson::parse("[false, 0, 0.0, \"\"]");
		FFDevJson arr_json{(arr_entry).Get()};
		arr_json.freeze(false);
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> arr_ref = FDevReflections::from_json(arr_json);
		// 連想配列(Json) ※リフレクション上は構造体型として扱われる
		TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> map_entry = FFDevJson::parse("{\"a\": false, \"b\": 0, \"c\": 0.0, \"d\": \"\"}");
		FFDevJson map_json{(map_entry).Get()};
		map_json.freeze(false);
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> map_ref = FDevReflections::from_json(map_json);
		// 各要素に代入
		TArray<FDevIReflection*> values = {
			{(bool_ref).Get()},
			{(int_ref).Get()},
			{(float_ref).Get()},
			{(str_ref).Get()},
		};
		int index = 0;
		for (auto& value : values) {
			// Jsonは順序保証ありのため、indexによって定義順に参照可能
			arr_ref->under_at(index)->assign(value);
			map_ref->under_at(index)->assign(value);
			index++;
		}
	}
};
