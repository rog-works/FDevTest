from unittest import TestCase

from UE5.CoreUObject.UObject.Object import GetTransientPackage

from compatible.const.const_asset import AssetNames
from FDev.Main.Core.Lang.DI.DIProvider import DIProvider
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN


class TestDIProvider(TestCase):
	def test_resolve(self) -> None:
		entry = DIProvider.load_definitions(AssetNames.DI.value)
		definitions = Json(entry.addr)
		di = DIProvider.new_di(definitions, GetTransientPackage())
		for definition in definitions['symbols'].entries:
			uclass = ClassDSN.from_dsn(definition.at(0).as_string).resolve_class()
			self.assertTrue(di.on.resolve(uclass).on.IsA(uclass))
