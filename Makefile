# ビルド用の Makefile 本体は共通リポジトリ tools-zmk-local-build（submodule tools/）にある。
-include tools/zmk-config.mk
ifeq ($(wildcard tools/zmk-config.mk),)
$(error tools/ がありません。git submodule update --init を実行してください)
endif
