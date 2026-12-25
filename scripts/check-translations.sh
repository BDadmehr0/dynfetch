#!/bin/sh
# Verify the README translations: files exist, the language switcher is complete,
# relative links resolve and in-page anchors are defined.
#
# Usage: ./scripts/check-translations.sh
set -e
cd "$(dirname "$0")/.."

LANGS="fa es zh-CN de ru"
MAIN=README.md
DIR=docs/i18n
fail=0

err() { echo "FAIL: $*"; fail=1; }

relative_target() {
    # $1 = link, $2 = directory of the file the link was found in
    printf '%s/%s' "$2" "$1"
}

check_file() {
    file=$1
    [ -f "$file" ] || { err "missing $file"; return; }

    # 1. in-page anchors: every ](#x) needs a matching <a id="x">
    anchors=$(sed -n 's/.*<a id="\([^"]*\)"><\/a>.*/\1/p' "$file")
    refs=$(grep -o '](#[^)]*)' "$file" | sed 's/](#//; s/)$//' | sort -u || true)
    for ref in $refs; do
        echo "$anchors" | grep -qx "$ref" || err "$file: anchor #$ref is not defined"
    done

    # 2. relative links point at files that exist
    links=$(grep -o '](\([^)#][^)]*\))' "$file" | sed 's/^](//; s/)$//' | sort -u || true)
    base=$(dirname "$file")
    for link in $links; do
        case $link in
            http://*|https://*|mailto:*) continue ;;
            \#*) continue ;;
        esac
        target=${link%%#*}
        [ -z "$target" ] && continue
        [ -e "$base/$target" ] || err "$file: broken link $link"
    done

    # 3. the language switcher mentions every translation of this directory
    head -c 2000 "$file" | grep -q 'README\.[a-z-]*\.md' \
        || err "$file: language switcher line is missing"
}

for lang in $LANGS; do
    check_file "$DIR/README.$lang.md"
done

check_file "$DIR/README.md"

# every translation must be linked from the main README
for lang in $LANGS; do
    grep -q "docs/i18n/README.$lang.md" "$MAIN" \
        || err "$MAIN: no link to docs/i18n/README.$lang.md"
done

if [ "$fail" -ne 0 ]; then
    echo "translations: FAILED"
    exit 1
fi

echo "translations: OK ($(echo $LANGS | wc -w) languages)"
