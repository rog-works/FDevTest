from typing import ClassVar
from unittest import TestCase

from tranp.app.compatible.cpp.cvar import CP
from tranp.app.test.helper import data_provider
from UE5.Core.Misc.App import App
from UE5.CoreUObject.UObject.Object import GetTransientPackage

from compatible.const.const_asset import AssetDomains
from FDev.Editor.Asset.AssetMakerFactory import MakerTags
from FDev.Editor.Bin.AssetMakerCommandlet import ArgKeys, AssetMakerCommandlet
from FDev.Main.Core.Asset.AssetPaths import AssetPaths
from FDev.Main.Core.Lang.DI.DIProvider import DIProvider
from FDev.Main.Core.Lang.DI.Locator import Locator
from FDev.Main.Core.Lang.IO.Files import Files
from FDev.Main.Core.Lang.Json.Json import Json


class TestAssetMakerCommandlet(TestCase):
	__locator: ClassVar[CP[Locator] | None] = None

	@property
	def locator(self) -> CP[Locator]:
		if TestAssetMakerCommandlet.__locator is None:
			definitions = Json.parse(Files.load(AssetPaths.to_master_filepath(AssetDomains.TestDI.value)))
			di = DIProvider.new_di(Json(definitions.addr), GetTransientPackage())
			di.on.bind(Locator.StaticClass(), di)
			TestAssetMakerCommandlet.__locator = di

		return di

	@data_provider(lambda: [
		(MakerTags.MFs.value, AssetPaths.to_mf_src('mask_polygon')),
	])
	def test_Main(self, tag: str, src: str) -> None:
		comm = self.locator.on.factory_of(AssetMakerCommandlet)
		arg_value = f'{tag}: {src}' if src else tag
		comm.on.Main(f'path/to/UE5/Engine/Binaries/Win64/UnrealEditor.exe {App.GetProjectName()}.uproject -run={AssetMakerCommandlet.__name__} -{ArgKeys.Maker.value}="{arg_value}"')
