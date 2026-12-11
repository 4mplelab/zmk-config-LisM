# keymap-drawer

キーマップを SVG で可視化するための設定です。

## 自動生成（GitHub Actions）

`config/lism.keymap`・`config/lism.json`・`keymap-drawer/config.yaml` をpushすると、GitHub Actions が自動的に SVG を生成してコミットします。  
通常はこちらを使用してください。

keymap-drawer は `zmk,combos` のコンボしか読まないため、キーマップのコピーで実行時コンボ（`cormoran,runtime-combo-defaults`）を `zmk,combos` に置き換えてから読み込みます。

---

## ローカルでの実行（Mac）

ローカルで SVG を確認したい場合の手順です。  
コマンドはすべて **`zmk-config-LisM` フォルダ直下で実行**してください。

### インストール

#### pipx のインストール

```bash
brew install pipx
```

#### keymap-drawer のインストール

```bash
pipx install keymap-drawer
pipx ensurepath
source ~/.zshrc
```

### ファイル構成

```
keymap-drawer/
├── config.yaml   # keymap-drawer の設定（ラベル変換・描画設定）
└── lism.yaml     # parse済みのキーマップ（自動生成）

config/
├── lism.keymap   # ZMK キーマップファイル
└── lism.json     # キーボードの物理レイアウト定義
```

### コマンド

#### parse（.keymap → .yaml）

実行時コンボも描くため、置き換えたコピーを読み込みます。

```bash
sed 's/"cormoran,runtime-combo-defaults"/"zmk,combos"/' config/lism.keymap > /tmp/lism.keymap && \
keymap -c keymap-drawer/config.yaml parse -z /tmp/lism.keymap -o keymap-drawer/lism.yaml
```

#### draw（.yaml → .svg）

```bash
keymap -c keymap-drawer/config.yaml draw keymap-drawer/lism.yaml -j config/lism.json -o keymap-drawer/lism.svg
```

#### まとめて実行

```bash
sed 's/"cormoran,runtime-combo-defaults"/"zmk,combos"/' config/lism.keymap > /tmp/lism.keymap && \
keymap -c keymap-drawer/config.yaml parse -z /tmp/lism.keymap -o keymap-drawer/lism.yaml && \
keymap -c keymap-drawer/config.yaml draw keymap-drawer/lism.yaml -j config/lism.json -o keymap-drawer/lism.svg
```
