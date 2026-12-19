from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Reflection.Reflections import Reflections


class ExampleReflectionEntity:
	@classmethod
	def run(cls) -> None:
		# スカラー
		bool_ref = Reflections.new_bool(True)
		int_ref = Reflections.new_int(1)
		float_ref = Reflections.new_float(1.1)
		str_ref = Reflections.new_string('a')
		
		# 配列(Json) ※リフレクション上は構造体型として扱われる
		arr_entry = Json.parse('[false, 0, 0.0, \"\"]')
		arr_json = Json(arr_entry.addr)
		arr_json.freeze(on=False)
		arr_ref = Reflections.from_json(arr_json)
		
		# 連想配列(Json) ※リフレクション上は構造体型として扱われる
		map_entry = Json.parse('{\"a\": false, \"b\": 0, \"c\": 0.0, \"d\": \"\"}')
		map_json = Json(map_entry.addr)
		map_json.freeze(on=False)
		map_ref = Reflections.from_json(map_json)
		
		# 各要素に代入
		values = [bool_ref.addr, int_ref.addr, float_ref.addr, str_ref.addr]
		for index, value in enumerate(values):
			# Jsonは順序保証ありのため、indexによって定義順に参照可能
			arr_ref.on.under_at(index).on.assign(value)
			map_ref.on.under_at(index).on.assign(value)
