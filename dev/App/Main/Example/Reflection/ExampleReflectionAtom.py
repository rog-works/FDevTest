from typing import Annotated

from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import GenStruct, UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, UFUNCTION, UPROPERTY, USTRUCT

from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms


@Embed.struct
@Embed.ignore(GenStruct)
@Embed.alias('F', prefix=True)
@USTRUCT()
class ExampleReflectionAtomData(GenStruct):
  name: Annotated[str, UPROPERTY()]
  
  def __init__(self) -> None:
	  self.name = ''


@Embed.alias('U', prefix=True)
@UCLASS()
class ExampleReflectionAtomClass(UObject):
	data: Annotated[ExampleReflectionAtomData, UPROPERTY()]
	
	def __init__(self) -> None:
		super().__init__()
		self.data = ExampleReflectionAtomData()

	@UFUNCTION()
	def method(self) -> None: ...


class ExampleReflectionAtom:
	@classmethod
	def run(cls) -> None:
		# タイプを取得 ※Atomsは暗黙的不変型を返すため、ローカル変数に展開する場合は型を明示
		atom_type: Annotated[Atom, Embed.immutable] = Atoms.from_type(ExampleReflectionAtomData.StaticStruct())
		atom_class: Annotated[Atom, Embed.immutable] = Atoms.from_type(ExampleReflectionAtomClass.StaticClass())
		
		# メソッドを取得
		atom_func: Annotated[Atom, Embed.immutable] = atom_class.method_of('method')
		
		# プロパティーを取得
		atom_prop: Annotated[Atom, Embed.immutable] = atom_class.under_of(Atom.Contexts.Unders, 'data').under_of(Atom.Contexts.Unders, 'name')
		
		# プロパティーを列挙
		for index in range(atom_class.length(Atom.Contexts.Unders)):
			under: Annotated[Atom, Embed.immutable] = atom_class.under_at(Atom.Contexts.Unders, index)
