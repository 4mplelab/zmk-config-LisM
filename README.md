# LisM キーボード ファームウェア

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

自作キーボード LisMのファームウェアです。  
キーマップや設定は、ブラウザのアプリ [4mple Keeb Studio](https://github.com/4mplelab/keeb-studio) で変えられます。
公式の ZMK だけで作る版（ZMK Studio 用）は [zmk-official](https://github.com/4mplelab/zmk-config-LisM/tree/zmk-official) ブランチにあります（新しい機能は入れず、必要なときだけ直します）。

## ファームウェア

リリースのページから `lism-<版>.zip` を保存して開きます。中身は次のとおりです（`<版>` は v2.0.0 など）。

| ファイル | 説明 |
|---|---|
| `lism-right-cen-<版>.uf2` | 右手・セントラル（パソコンとつながる側） |
| `lism-left-per-<版>.uf2` | 左手・ペリフェラル |
| `lism-settings-reset-<版>.uf2` | 設定を消す（キーマップ・登録した接続先などをすべて消します） |
| `README.txt` | どれをどちらに書き込むか |
| `THIRD-PARTY-LICENSES.txt` | FW に入っているソフトウェアと、そのライセンス |

`cen` はセントラル、`per` はペリフェラルです。手元でビルドすると、版のない名前で `firmware_builds/` にできます。

## FW を最新にする（v2.2.0 以降）

v2.2.0 以降の FW は、ブラウザから更新できます。

1. 右手を USB でつなぎ、[4mple Keeb Studio](https://4mple-keeb-studio.pages.dev/) でつなぐ
2. キーボードでロックを解除し、「本体」の画面で **「最新にする」** を押す
3. あとは画面の案内に従う。手順は、いま入っている FW で変わります

| いまの FW | 更新のしかた | 時間の目安 |
| --- | --- | --- |
| v2.2.2 以降（自己更新版） | キーボードが新しい FW を受け取って、自分で書き換えます。左手 → 右手の順に、待つだけで終わります。左手は右手を通して受け取るので、ケーブルの差し替えも、一覧から選ぶ操作もありません | 2〜3 分（左手 約 2 分、右手 約 20 秒）。左手を USB で送ると約 1 分 |
| v2.2.0〜v2.2.1（書き込みモード更新版） | 書き込みモードにして書き込みます。右手が終わったら、案内に従って左手につなぎ替えます。v2.2.2 に上げるときも、この手順です（次の更新からは自己更新になります） | 約 3 分（書き込みは片手 約 30 秒。つなぎ替えや一覧から選ぶ時間を含む） |
| v2.1.1 以前 | 一度だけ `.uf2` を書き込んでください | — |

> [!IMPORTANT]
> **「完了」が出るまで、両手とも電源を切らず、右手のケーブルを抜かないでください。**
> 自己更新版では、送り終えたあとも、右手が 20 秒ほど自分で書き換えます。
>
> 途中で電源が切れたときは、右手を USB でつなぎ直してください。更新の画面が書き直します。
> 画面を閉じたあとで `XIAO-SENSE` のドライブが出ているときは、`lism-right-cen-<版>.uf2` をそのドライブにコピーすると戻ります（設定は消えません）。

更新は USB でつないで行います（Bluetooth ではできません）。

[ファームウェア更新ページ](https://4mplelab.github.io/zmk-feature-web-firmware-updater/)からも、同じように更新できます。

自己更新版は、新しい FW を XIAO の外付けフラッシュ（2 MB）にいったん受け取ってから書き換えます。そのために、外付けフラッシュの先頭 756 KB を使います（`boards/shields/lism/lism_staging.dtsi`）。ほかのことには使っていません。

この仕組みは [zmk-feature-web-firmware-updater](https://github.com/4mplelab/zmk-feature-web-firmware-updater) を使っています。リリースのたびに、FW をこのリポジトリの GitHub Pages に置きます（`release.yml` の `pages`）。

## FW を更新するとき（設定を引き継ぐ）

> **リリースノートに「設定が消える」とある版（設定の保存領域を広げた 4mple Keeb Studio 対応の版など）に更新するときの手順です。**
> その版をそのまま書き込むと、キーマップ・コンボ・BLE の登録などの設定がすべて消えます。
> ほかの版の更新では、この手順はいりません。

4mple Keeb Studio だけでできます（DYA Studio など、ほかのアプリは使いません）。

1. **いまの FW のまま**、4mple Keeb Studio でキーボードにつなぎ、「バックアップ」→「ファイルに保存」で保存します。
   項目はチェックを入れたままで大丈夫です。

   <img src="docs/images/migration/1-save.png" alt="ファイルに保存" width="420">

2. 左右とも、**先に設定を消す FW（`lism-settings-reset-<版>.uf2`）を書き込みます。**
   そのあと、新しい FW を書き込みます。
3. 4mple Keeb Studio でつなぎ直し、「バックアップ」→「ファイルから戻す」に、1 で保存したファイルを置きます。

   <img src="docs/images/migration/2-restore-drop.png" alt="ファイルから戻す" width="420">

4. 戻す内容が出るので、確かめて「戻す」を押します。

   <img src="docs/images/migration/3-restore-confirm.png" alt="戻す前の確認" width="760">

5. 画面の右上の保存ボタンを押して、キーボードに保存します。

   <img src="docs/images/migration/4-save-bar.png" alt="キーボードに保存" width="236">

6. BLE の登録（ペアリング情報）は戻りません。
   相手の機器でキーボードを削除してから、登録し直してください。

長押しの細かい設定（flavor など）は、前の FW にない設定なので、新しい FW の初期値から始まります。

> **前の版（v1.x）に戻すときや、v1.x から v2.x にもう一度上げるときも、先に v2.1.1 以降の設定を消す FW を左右に書き込んでください。**
> v1.x と v2.x では設定の保存場所が重なっていて、v1.x の設定を消す FW では一部が消えずに残ります。
> 残った古い BLE の登録やキーマップを読むと、つながらなかったり、キーが「不明」になったりします。

JIS 設定の PC でも、記号がずれずに入力できます。
4mple Keeb Studio の「接続」で、接続先ごとに「配列（US / JIS）」と「Ctrl の入れ替え」を選びます（[zmk-feature-endpoint-layout-shift](https://github.com/4mplelab/zmk-feature-endpoint-layout-shift)）。

拡張ソケットのモジュール（キースイッチ、垂直・水平ロータリーエンコーダー、4wayスティック、トラックボール）は、FW を書き換えずに切り替えられます（[ZeroShift](https://github.com/4mplelab/zmk-feature-zeroshift)）。[ZeroShift の設定画面](https://te9no.github.io/zmk-feature-zeroshift/)で、Studio のロックを解除してからモジュールを選んで保存し、その側を再起動すると有効になります。

<details>
<summary>古い手順 (ローカルビルド)</summary>

GitHub Actionsでのビルドは毎回2分-3分かかりますが、ローカル環境では40秒〜1分で完了します。(PCスペックによって前後します)  
キーマップの変更など、少し試したいだけでも時間がかかるActionsに比べ、ローカルビルドなら素早く試行錯誤ができます。

### 必要なもの
- [Visual Studio Code](https://code.visualstudio.com/)
- [Docker Desktop](https://www.docker.com/products/docker-desktop/)
- VS Code拡張機能: [Dev Containers](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers)

### 手順
1.  **準備**  
    1.  このリポジトリをPCにcloneします（`git clone --recursive <URL>`。ビルド用スクリプトはsubmodule `tools/` にあります）。
    2.  Docker Desktopを起動します。
    3.  VS Codeでこのフォルダを開きます。
    4.  右下に表示される「Reopen in Container(コンテナーで再度開く)」ボタンをクリックします。  
        (初回は環境構築に時間がかかります)

2.  **ビルド（ファームウェア作成）**  
    VS Codeのターミナルで、以下のいずれかのコマンドを実行します。

    > [!TIP]
    > **並列ビルドで時間を短縮！**  
    > ビルドはCPUコアを最大限に活用して並列実行できます。  
    > 特に多くのファームウェアを一度にビルドする際に効果的です。  
    > 並列数は自動でCPUコア数に設定されますが、環境変数 `PARALLEL` で指定することも可能です（例: `PARALLEL=4 make all_p`）。

    > [!NOTE]
    > このブランチのcentral向けファームウェアはすべて最初から Studio の USB 接続(`studio-rpc-usb-uart`)を含んでいるため、
    > `make` / `make all_p`（ZMK Studioサポートなし想定）と `make all_studio` / `make all_studio_p`（あり想定）は
    > このブランチでは同じ7ファームウェアを生成します（`build.yaml`のartifact-nameに`studio`を含む個別エントリが無いため）。

    - **すべてのファームウェアを並列で一度に作成する場合(ZMK Studioサポートなし):**
      ```bash
      make
      ```

    - **すべてのファームウェアを並列で一度に作成する場合(ZMK Studioサポートあり):**
      ```bash
      make all_studio_p
      ```

    - **すべてのファームウェアを逐次で一度に作成する場合(ZMK Studioサポートなし):**
      ```bash
      make all
      ```

    - **すべてのファームウェアを逐次で一度に作成する場合(ZMK Studioサポートあり):**
      ```bash
      make all
      ```

    - **作成するファームウェアを選びたい場合:**
      ```bash
      make single
      ```
      表示されたリストから、作成したいファームウェアの番号を入力してEnterキーを押します。  
      (キーマップ変更のみであれば、lism_right_xxxxのみでOKです)

    - **作成されたファームウェアを全削除:**
      ```bash
      make clean
      ```

3.  **完成**  
    ビルドが完了すると、`firmware_builds` フォルダの中に `.uf2` ファイルが作成されます。  
    このファイルをキーボードに書き込むことで、ファームウェアが更新されます。

### 更新方法

> [!WARNING]
> **設定の保存領域を広げた版（4mple Keeb Studio 対応の版）に更新すると、キーボードに保存されている設定が一度すべて消えます。**
> 書き込む前に、下の「[FW を更新するとき（設定を引き継ぐ）](#fw-を更新するとき設定を引き継ぐ)」の手順で設定を保存してください。

この設定ファイル（リポジトリ）や、キーボードファームウェアのコア部分であるZMK等が更新された場合の手順です。

1.  **最新版の取得**  
    VS Codeのターミナルで、以下のコマンドを実行して設定ファイルを最新の状態にします。
    ```bash
    git pull
    git submodule update --init
    ```

2.  **依存関係の更新**  
    続けて、以下のコマンドを実行して、ファームウェアのコア部分を更新します。
    ```bash
    make setup-west
    ```
    *(内部で `west update` が実行され、必要なファイルが更新されます)*

3.  **ビルド**  
    更新が完了したら、上記「ビルド（ファームウェア作成）」の手順でファームウェアを再作成してください。

<br>

### 概要
このリポジトリは、ZMKユーザー設定のローカルビルド環境を提供します。  
GitHub Actionsの`build-user-config.yml`に近いフローをVS Code Devcontainer上で再現し、依存取得物はリポジトリ直下の`_west`（Git管理外）にまとめ、ビルド成果物は`firmware_builds`に集約します。

### 前提
- VS Code と Dev Containers拡張
- Dockerが動作していること
- リポジトリに以下が存在すること
  - `config/west.yml`
  - `config/lism.keymap`
  - `.devcontainer/Dockerfile` と `devcontainer.json`
  - `build.yaml`（ビルド定義）

### 構成
- **Devcontainer**:
  - ベースイメージ: `zmkfirmware/zmk-build-arm:stable`
  - 追加ツール: `yq`（YAMLパース用）
- **Westワークスペース**（Git管理外）:
  - `_west/` 配下に依存取得物（zephyr, modules, zmk等）を配置
  - `_west/config/west.yml` は `config/west.yml` へのシンボリックリンク
- **スクリプト**（submodule `tools/` = [tools-zmk-local-build](https://github.com/4mplelab/tools-zmk-local-build)）:
  - `tools/zmk-config.mk`: Makefile本体（直下の `Makefile` から読み込む）
  - `tools/setup-west.sh`: `_west` の初期化と `west update`
  - `tools/scripts/build-matrix.sh`: `build.yaml`のinclude行列を一括ビルド
  - `tools/scripts/build-single.sh`: `build.yaml`のエントリをメニュー化して選択ビルド
  - `tools/scripts/lib/build-helpers.sh`: 成果物コピーの共通ロジック
  - `tools/scripts/west-common.sh`: パス設定とツールチェック
- **成果物**:
  - `firmware_builds/` に `*.uf2`（優先）または `*.bin` をコピー

### セットアップについて
Devcontainer起動時に`postCreateCommand`により自動でセットアップが行われます。  
手動でセットアップを実行する場合は、以下のコマンドを使用します。
```bash
make setup-west
```
セットアップが成功すると、`_west`配下に `.west`, `zephyr`, `modules`, `zmk` などが配置されます。

### コマンド一覧
- `make setup-west`: ワークスペースの初期セットアップ
- `make` / `make matrix`: `build.yaml`に基づき全ファームウェアをビルド
- `make single` / `make single-select`: ビルドするファームウェアを選択
- `make clean`: `firmware_builds` フォルダを削除
- `make licenses`: FW に入っているソフトウェアとライセンスの一覧 `THIRD-PARTY-LICENSES.txt` を作り直す（`config/west.yml` か `build.yaml` を変えたら実行してコミットする。古いままだとリリースが止まります）

### FAQ
- **`.west`がリポジトリ直下にできてしまう**
  - `west init -l`は「manifestの親ディレクトリ」を初期化先とします。本環境では`_west/config/west.yml`をリンクし、`west init -l ./_west/config` とすることで`_west`がワークスペースになります。`make setup-west`はこの流れを自動化します。
- **`zmk/app`が見つからない**
  - `_west/zmk`が取得されているか、`west update`が成功しているか確認してください。`config/west.yml`にZMKが含まれている必要があります。
- **`.uf2`が生成されない**
  - ターゲットによっては`.bin`ファイルが生成されます。その場合でも`firmware_builds`にコピーされます。
- **Git管理外にしたい**
  - 依存取得物は`.gitignore`で管理外に設定済みの`_west`フォルダに集約されています。

### トラブルシューティング
- **`west not found` / `yq not found`**
  - コマンドはDevcontainer内で実行する必要があります。  
    `west`はベースイメージに、`yq`はDockerfileでインストールされます。
- **`No firmware found`**
  - `west build`のログと`BUILD_DIR/zephyr`内を確認してください。
    `shield`や`overlay-path`の指定に誤りがないか確認が必要です。
- **overlayの解決に失敗する**
  - `_west`配下に該当パスが存在するか、スペルや構造を確認してください。
    `west list`で取得済みプロジェクトを点検できます。

</details>

## セントラル／ペリフェラルの入れ替え

LisM は左右どちらでも「セントラル（Central）」と「ペリフェラル（Peripheral）」を選べます。  
既定は右セントラルですが、左セントラル構成も用意できます。
1. `build.yaml` の「Central = Left」ブロックを有効化。
1. `build.yaml` の「Central = Right」ブロックを無効化。
1. ビルドして書き込み

## リンク
- [ドキュメント](https://4mplelab.github.io/LisM/)
- [販売ページ](https://shop.4mple-lab.com/items/119269662)


## Chirakey 用の入力通知

セントラルで `zmk-feature-input-stream`（4mplelab のフォーク、`feature/secure-stream-v2`）の、認証・暗号化のモード（`CONFIG_ZMK_INPUT_STREAM_SECURE=y`）を有効にしています。
ペリフェラルと、設定を消す FW では有効にしません。

- 初回だけ、Chirakey の接続中にキーボードで Studio を解除します（`&studio_unlock`）。アプリが自動で登録します。
- 登録後は、Studio がロック中でも、押したキーとレイヤーを表示できます。
