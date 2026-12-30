#!/bin/sh
# dynfetch smoke tests - run with `make test`
set -e
cd "$(dirname "$0")/.."

DF=./dynfetch
fail() { echo "FAIL: $1"; exit 1; }

# Set DYNFETCH_TEST_VERBOSE=1 to trace every command (handy when CI is red).
[ -n "$DYNFETCH_TEST_VERBOSE" ] && set -x

[ -x "$DF" ] || fail "dynfetch binary not built"

# informational actions
$DF --version | grep -q "^dynfetch " || fail "--version"
$DF --help >/dev/null || fail "--help"
$DF --help logo >/dev/null || fail "--help logo"
$DF --help animation >/dev/null || fail "--help animation"
$DF --help config >/dev/null || fail "--help config"
$DF --help colors >/dev/null || fail "--help colors"
$DF --help markdown >/dev/null || fail "--help markdown"
$DF --list-modules | grep -q "^cpu" || fail "--list-modules"
$DF --list-logos | grep -q "^cube" || fail "--list-logos"
$DF --list-features | grep -q "^animation" || fail "--list-features"
$DF --list-config-paths >/dev/null || fail "--list-config-paths"
$DF --list-data-paths | grep -q "animations" || fail "--list-data-paths"
$DF --print-structure | grep -q "title:separator" || fail "--print-structure"
$DF --print-logos | grep -q "cube" || fail "--print-logos"

# static render (pipe mode: no colors, no animation)
out=$($DF --pipe)
echo "$out" | grep -q "os " || fail "--pipe missing os module"
echo "$out" | grep -q "cpu " || fail "--pipe missing cpu module"
echo "$out" | grep -q "memory " || fail "--pipe missing memory module"
esc=$(printf '\033')
case "$out" in *"$esc"*) fail "--pipe should not emit ANSI codes";; esac

# still frame
$DF --pipe --logo-animation-frame 3 >/dev/null || fail "still frame"
$DF --pipe --logo none | grep -q "os " || fail "--logo none"
# key types: "string" prints the key, "none" hides it but keeps the value.
# Never assert a specific distribution here - CI runners are Ubuntu while a
# developer machine may be Debian, Arch, ... - so the expected value comes from
# --json instead of a hardcoded string.
os_value=$($DF --json | python3 -c 'import json, sys
print(next(m["result"]["data"] for m in json.load(sys.stdin) if m["type"] == "os"))')
[ -n "$os_value" ] || fail "key-type: empty os value in JSON"

$DF --pipe --key-type none | grep -qF "$os_value" \
    || fail "key-type none (value missing)"
$DF --pipe --key-type none | grep -qE "^[[:space:]]*os[[:space:]]*:" \
    && fail "key-type none should hide keys" || true
$DF --pipe --key-type string | grep -qE "^[[:space:]]*os[[:space:]]*:" \
    || fail "key-type string"

# structure & toggles
$DF --pipe -s title:os:cpu:memory:break | grep -q "cpu " || fail "-s"
$DF --pipe --structure-disabled cpu | grep -q "cpu " \
    && fail "structure-disabled cpu" || true
$DF --pipe --structure-disabled cpu | grep -q "os " \
    || fail "structure-disabled keeps others"

# json
j=$($DF --json)
echo "$j" | grep -q '"type": "os"' || fail "--json missing os"
echo "$j" | grep -q '"type": "memory"' || fail "--json missing memory"
echo "$j" | python3 -c "import json,sys; json.load(sys.stdin)" \
    || fail "--json is not valid JSON"

# Space-separated numeric arguments, including the optional watch interval.
$DF --config none --watch 3 --gen-config | grep -q '^watch[[:space:]]*3$' \
    || fail "--watch 3"
$DF --config none -w --gen-config | grep -q '^watch[[:space:]]*1$' \
    || fail "-w without an interval"
padded=$($DF --config none --pipe -s os --logo-animation-frame 1 --logo-padding 2)
sides=$($DF --config none --pipe -s os --logo-animation-frame 1 \
    --logo-padding-left 2 --logo-padding-right 2)
[ -n "$padded" ] && [ "$padded" = "$sides" ] || fail "--logo-padding 2"

# formatting options
$DF --pipe --percent-type 2 | grep -q "\[" || fail "percent bar"
$DF --pipe --key-type icon >/dev/null || fail "key-type icon"
# key types: "string" prints the key, "none" hides it but keeps the value.
# Never assert a specific distribution here - CI runners are Ubuntu while a
# developer machine may be Debian, Arch, ... - so the expected value comes from
# --json instead of a hardcoded string.
os_value=$($DF --json | python3 -c 'import json, sys
print(next(m["result"]["data"] for m in json.load(sys.stdin) if m["type"] == "os"))')
[ -n "$os_value" ] || fail "key-type: empty os value in JSON"

$DF --pipe --key-type none | grep -qF "$os_value" \
    || fail "key-type none (value missing)"
$DF --pipe --key-type none | grep -qE "^[[:space:]]*os[[:space:]]*:" \
    && fail "key-type none should hide keys" || true
$DF --pipe --key-type string | grep -qE "^[[:space:]]*os[[:space:]]*:" \
    || fail "key-type string"
$DF --pipe --separator " = " | grep -q " = " || fail "--separator"
$DF --pipe --stat | grep -q "ms)" || fail "--stat"
$DF --pipe --color-keys cyan >/dev/null || fail "--color-keys"
$DF --pipe --logo-color-1 red --logo-color-2 blue >/dev/null \
    || fail "--logo-color-N"
$DF --pipe --color "red;green;blue" >/dev/null || fail "--color"
$DF --pipe --size-binary-prefix SI >/dev/null || fail "size prefix"
$DF --pipe --duration-abbreviation >/dev/null || fail "duration abbrev"

# animation import
$DF --file animations/template.anim --pipe >/dev/null \
    || fail "--file template"
$DF --file-raw animations/template.anim --pipe >/dev/null \
    || fail "--file-raw template"
$DF --logo-import animations/template.anim --pipe >/dev/null \
    || fail "--logo-import alias"
$DF --logo template --pipe >/dev/null || fail "--logo by name"
$DF --logo-type file --logo animations/template.anim --pipe >/dev/null \
    || fail "--logo-type file"

# config files
cat > /tmp/dynfetch-test.conf <<'EOF'
# test config
structure   title:os:kernel:break
colorKeys   cyan
separator   " = "
EOF
out=$($DF -c /tmp/dynfetch-test.conf --pipe)
echo "$out" | grep -q " = " || fail "config separator"
echo "$out" | grep -q "kernel " || fail "config structure"
$DF --config none --pipe >/dev/null || fail "--config none"
$DF --gen-config >/dev/null || fail "--gen-config"
rm -f /tmp/dynfetch-test.conf

# frame dump (used by the demo GIF script)
rm -rf /tmp/dynfetch-frames
$DF --dump-frames /tmp/dynfetch-frames --dump-count 4 \
    2>/dev/null >/dev/null || fail "--dump-frames"
[ -f /tmp/dynfetch-frames/frame_000.ans ] || fail "dumped frame missing"
rm -rf /tmp/dynfetch-frames

# errors
$DF --no-such-option >/dev/null 2>&1 && fail "unknown option accepted" || true
$DF -s nosuchmodule >/dev/null 2>&1 && fail "bad module accepted" || true
$DF --file /does/not/exist.anim >/dev/null 2>&1 \
    && fail "bad file accepted" || true

echo "all smoke tests passed"
