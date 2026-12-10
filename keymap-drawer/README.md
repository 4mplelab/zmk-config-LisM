# keymap-drawer

キーマップを SVG で可視化するための設定です。

## 自動生成（GitHub Actions）

`config/*` または `keymap-drawer/config.yaml` をpushすると、GitHub Actions が自動的に SVG を生成してコミットします。  
通常はこちらを使用してください。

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

```bash
keymap -c keymap-drawer/config.yaml parse -z config/lism.keymap -o keymap-drawer/lism.yaml
```

#### draw（.yaml → .svg）

```bash
keymap -c keymap-drawer/config.yaml draw keymap-drawer/lism.yaml -j config/lism.json -o keymap-drawer/lism.svg
```

#### まとめて実行

```bash
keymap -c keymap-drawer/config.yaml parse -z config/lism.keymap -o keymap-drawer/lism.yaml && \
keymap -c keymap-drawer/config.yaml draw keymap-drawer/lism.yaml -j config/lism.json -o keymap-drawer/lism.svg
```


## Chirakeyの表示用定義

`keymap-viewer.yaml`は、ベースレイヤーの9コンボ・QのTap Dance・既存emojiマクロの表示用定義です。Chirakey 0.13.0の「文字・記号 → コンボ・複合動作の表示用YAML」で読み込み、保存します。接続しただけでは標準ZMKコンボは取得されません。FWの動作は`config/lism.keymap`が定義します。コンボやマクロを変更したときは表示用定義も更新してください。

コンボ: DF→(、SD→[、SA→{、JK→)、KL→]、L;→}、RU→-、EI→+、WO→=。レイヤー0限定、50ms。同時押しで元の文字を入力したい場合は50ms以上ずらしてください。

Qは1回でQ、200ms以内に2回でEscです（Tap Dance）。単独のQは判定待ちがあり、別のキーを押すと判定が確定します。Studioで保存済みのキーマップはFWの初期割当を上書きするため、Qが以前のままならStudioでQ位置を「Q / Esc」に変更してください。
