FDev試用環境
===

# 概要

* Unreal Engine用プラグインFDevの試用環境
* [FDev](https://github.com/rog-works/FDev)

# 機能

* C++ビルド
* アセット生成

# 必須要件

## プラグイン

* Unreal Engine >= 5.8

## Python開発環境

* Python >= 3.13
* [Lark](https://lark-parser.readthedocs.io/en/latest/index.html) >= 1.3.1
* [Jinja2](https://github.com/pallets/jinja) >= 3.1.6
* [PyYAML](https://pypi.org/project/PyYAML/) >= 6.0.3
* [NumPy](https://numpy.org/ja/) >= 2.2.5
* [tranp](https://github.com/rog-works/tranp) >= 0.9.26

# インストール

## プラグイン

```bash
# プロジェクトのルートディレクトリーに移動
$ cd path/to/FDevTest

# Pluginsディレクトリーに移動
$ cd Plugins

# FDevをダウンロード ※ZIPダウンロードでも可
$ git clone git@github.com:rog-works/FDev.git
```

## Python開発環境

```bash
# プロジェクトのルートディレクトリーに移動
$ cd path/to/FDevTest

# devディレクトリーに移動
$ cd dev

# シンボリックリンクを作成 ※Windows仕様で記載。管理者権限が必須
$ mklink /D FDev ../Plugins/FDev/dev/FDev
$ mklink /D UE5 ../Plugins/FDev/dev/UE5
$ mklink /D compatible ../Plugins/FDev/dev/compatible
$ mklink /D vendor ../Plugins/FDev/dev/vendor
```

# コマンド

```bash
$ cd dev

# テスト実行(Python)
$ bin/test.sh

# トランスパイル(Python -> C++)
$ bin/transplie.sh

# キャッシュの削除 ※通常は実行不要。トラブル等の対処に利用
$ bin/cache.sh -d
```

# C++ビルド

* VSCode上で「Shift + Ctrl + B」
* 表示されたメニューから「Compile Editor Dev FDevTest」を選択
* 完了すると「Build success!」という通知が表示

# アセット生成

```bash
# マスターデータをコピー
$ cp -r Plugins/FDev/Content/master/app Content/master
```

* VSCode上で「Shift + Ctrl + B」
* 表示されたメニューから「Make Asset」を選択
* 完了すると「Build success!」という通知が表示

# 互換性

* 本リポジトリーは実験的なプロジェクトであり、作者自身の課題を解決するために開発しています
* 事前の告知なく破壊的な仕様変更を行う可能性があり、バージョン毎の動作・互換性を保証するものではない旨、予めご理解ください
* 継続的な利用にあたってはバックアップを推奨します

# ライセンス

* [MIT](LICENCE)
* 本リポジトリー内の既存の成果物に関しては、MITライセンスに従います
* 本リポジトリーを利用し、独自に実装したデータから生成した成果物に関しては、本ライセンスの対象外です
