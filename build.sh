#!/bin/sh
# Standalone POSIX verification build script generated from this repository's build tables.
set -eu
TARGET='gt'; PRIMARY_KIT_VAR='PSYQ_4_1'
CONFIG_DIR='config/gt'
BUILD_MODE='kit-libraries'
NEEDS_DOS=1
NEEDS_DIRECT_CC=1
NEEDS_GNU_AS=1
NEEDS_EXTERNAL_TOOLS=1
GNU_AS_VAR='GNU_AS_2_8_1_ECOFF_ALIGN4'
EXTERNAL_TOOL_VARS='AS_NEWSOS_AS_2_11 AS_UNIX_MIPS_AS_REORDER CC1_GCC_2_6_0_SONY_NEWS CC1_GCC_2_7_2_SONY_LIB_4X'
NATIVE_OVERRIDE_VARS='CPP_CYGNUS_2_7_2_970404 CC1_CYGNUS_2_7_2_970404'
HAS_ASSETS=1; HAS_STATED=0; HAS_UNIT_RECIPES=1; COMMONS_ORDER=''
usage() {
    cat <<'EOF'
Usage: sh build.sh [--build-dir DIR] [--report DIR] [-j|--jobs N] [PROGRAM...]
Kits (psyq-4.1): PSYQ_4_1, IDO | PSYQ_ROOTS / PSYQ_ROOTS_LINES
Host GNU tools: GNU_LD_2_9_1_ECOFF_ALIGN4 / GNU_LD (build: sh config/gt/tools/build-gnu-ld-ecoff.sh), GNU_AS_2_8_1_ECOFF_ALIGN4 / GNU_AS
Native open-source compiler overrides (optional; host binary, skips period .exe SHA-256): CPP_CYGNUS_2_7_2_970404, CC1_CYGNUS_2_7_2_970404
Host: HOST_CC (C99 compiler), JOBS (default: CPU count), WIN32_RUNNER, DOS_RUNNER / DOS_RUNNER_BIN (+ DOS_RUNNER_ARGS), CC_RUNNER, LIB_DIR
Retail PSLZ packing: PSLZ_DONOR (any retail disc PSLZ executable) or ORIG_DIR
External tools: AS_NEWSOS_AS_2_11, AS_UNIX_MIPS_AS_REORDER, CC1_GCC_2_6_0_SONY_NEWS, CC1_GCC_2_7_2_SONY_LIB_4X
Retail executables: <PROGRAM>_EXE (see config/gt/link/programs.tsv) or ORIG_DIR
EOF
}
export MSYS_NO_PATHCONV=1; export MSYS2_ARG_CONV_EXCL='*'
unset C_INCLUDE_PATH CPLUS_INCLUDE_PATH GCC_EXEC_PREFIX COMPILER_PATH SN_PATH PSYQ_PATH
IS_WINDOWS=0
case "$(uname -s 2>/dev/null || echo unknown)" in
    MINGW*|MSYS*|CYGWIN*) IS_WINDOWS=1 ;;
    *) [ "${OS:-}" = "Windows_NT" ] && IS_WINDOWS=1 ;;
esac

host_path() {
    if [ "$IS_WINDOWS" = "1" ] && command -v cygpath >/dev/null 2>&1; then
        cygpath -w "$1"
    else
        printf '%s\n' "$1"
    fi
}

# Resolve a directory to its physical absolute path with CDPATH suppressed so
# build, tool, header, and kit-library paths survive per-unit and link cwd changes.
resolve_physical_dir() (
    [ -n "${1:-}" ] || exit 1
    case "$1" in -*) set -- "./$1" ;; esac
    CDPATH= cd -P "$1" && pwd -P
)

file_sha256() {
    if command -v sha256sum >/dev/null 2>&1; then
        sha256sum "$1" | awk '{print tolower($1)}'
    elif command -v shasum >/dev/null 2>&1; then
        shasum -a 256 "$1" | awk '{print tolower($1)}'
    else
        echo "error: sha256sum or shasum is required" >&2
        exit 1
    fi
}
tool_path() {
    if [ "$IS_WINDOWS" = "1" ] && command -v cygpath >/dev/null 2>&1; then
        cygpath -m "$1"
    else
        printf '%s\n' "$1"
    fi
}

ensure_host_tool() {
    _ht_src="$1" _ht_base="$2"
    _ht_exe="$_ht_base"
    [ "$IS_WINDOWS" = "1" ] && _ht_exe="${_ht_base}.exe"
    _ht_stamp="${_ht_exe}.sha256"
    _ht_sha=$(file_sha256 "$_ht_src")
    if [ -x "$_ht_exe" ] && [ -f "$_ht_stamp" ] && [ "$(cat "$_ht_stamp")" = "$_ht_sha" ]; then
        printf '%s\n' "$_ht_exe"
        return 0
    fi
    mkdir -p "$(dirname "$_ht_exe")"
    _ht_tsrc=$(tool_path "$_ht_src")
    _ht_tmp="${_ht_exe}.tmp$$"
    [ "$IS_WINDOWS" = "1" ] && _ht_tmp="${_ht_base}.tmp$$.exe"
    _ht_ttmp=$(tool_path "$_ht_tmp")
    _ht_ok=0
    _ht_pflag=""
    [ "$IS_WINDOWS" != "1" ] && _ht_pflag="-pthread"
    if [ -n "${HOST_CC:-}" ]; then
        # shellcheck disable=SC2086
        case "$HOST_CC" in
            *cl|*cl.exe|*CL|*CL.EXE)
                _ht_cdir="$(dirname "$_ht_exe")/cl.$$"
                mkdir -p "$_ht_cdir"
                (cd "$_ht_cdir" && $HOST_CC /nologo /O2 "/Fe:${_ht_ttmp}" "$_ht_tsrc" >&2) && _ht_ok=1
                rm -rf "$_ht_cdir"
                ;;
            *)
                _ht_hm=$($HOST_CC -dumpmachine 2>/dev/null || true)
                case "$_ht_hm" in *mingw*|*windows*) _ht_hp="" ;; *) _ht_hp="-pthread" ;; esac
                $HOST_CC -std=c99 -O2 -Wall -Wextra $_ht_hp "$_ht_tsrc" -o "$_ht_ttmp" >&2 && _ht_ok=1
                ;;
        esac
    else
        # On Windows prefer a native compiler (MinGW/Clang/Zig/cl) over
        # Cygwin/MSYS so the helper uses CreateProcess rather than emulated fork.
        for _ht_cand in cc gcc clang; do
            if command -v "$_ht_cand" >/dev/null 2>&1; then
                if [ "$IS_WINDOWS" = "1" ]; then
                    case "$("$_ht_cand" -dumpmachine 2>/dev/null || true)" in *cygwin*|*msys*) continue ;; esac
                fi
                if "$_ht_cand" -std=c99 -O2 -Wall -Wextra $_ht_pflag "$_ht_tsrc" -o "$_ht_ttmp" >&2; then
                    _ht_ok=1
                    break
                fi
            fi
        done
        if [ "$_ht_ok" = "0" ] && command -v zig >/dev/null 2>&1; then
            if zig cc -std=c99 -O2 -Wall -Wextra $_ht_pflag "$_ht_tsrc" -o "$_ht_ttmp" >&2; then
                _ht_ok=1
            fi
        fi
        if [ "$_ht_ok" = "0" ] && command -v cl >/dev/null 2>&1; then
            _ht_cdir="$(dirname "$_ht_exe")/cl.$$"
            mkdir -p "$_ht_cdir"
            if (cd "$_ht_cdir" && cl /nologo /O2 "/Fe:${_ht_ttmp}" "$_ht_tsrc" >&2); then
                _ht_ok=1
            fi
            rm -rf "$_ht_cdir"
        fi
        if [ "$_ht_ok" = "0" ] && [ "$IS_WINDOWS" = "1" ]; then
            for _ht_cand in cc gcc; do
                if command -v "$_ht_cand" >/dev/null 2>&1; then
                    if "$_ht_cand" -std=c99 -O2 -Wall -Wextra -pthread "$_ht_tsrc" -o "$_ht_ttmp" >&2; then
                        _ht_ok=1
                        break
                    fi
                fi
            done
        fi
    fi
    if [ "$_ht_ok" != "1" ] || [ ! -f "$_ht_tmp" ]; then
        rm -f "$_ht_tmp"
        echo "error: failed to compile $_ht_src (set HOST_CC to a C99 compiler such as cc, gcc, clang, 'zig cc', or cl)" >&2
        return 1
    fi
    mv "$_ht_tmp" "$_ht_exe"
    printf '%s\n' "$_ht_sha" > "$_ht_stamp"
    printf '%s\n' "$_ht_exe"
}
resolve_native_override() {
    _ov_var="$1" _ov_val="$2"
    if [ -f "$_ov_val" ]; then
        case "$_ov_val" in
            *.exe|*.EXE) ;;
            *) [ -x "$_ov_val" ] || { echo "error: $_ov_var is not executable: $_ov_val" >&2; return 1; } ;;
        esac
        _ov_dir=$(resolve_physical_dir "$(dirname "$_ov_val")" 2>/dev/null) || { echo "error: $_ov_var invalid path: $_ov_val" >&2; return 1; }
        printf '%s/%s\n' "$_ov_dir" "$(basename "$_ov_val")"
        return 0
    elif command -v "$_ov_val" >/dev/null 2>&1; then
        command -v "$_ov_val"
        return 0
    fi
    echo "error: $_ov_var does not name an executable binary: $_ov_val" >&2
    return 1
}
detect_jobs() {
    if [ -n "${JOBS:-}" ]; then
        printf '%s\n' "$JOBS"
    elif command -v nproc >/dev/null 2>&1; then
        nproc
    elif command -v sysctl >/dev/null 2>&1 && sysctl -n hw.ncpu >/dev/null 2>&1; then
        sysctl -n hw.ncpu
    elif command -v getconf >/dev/null 2>&1 && getconf _NPROCESSORS_ONLN >/dev/null 2>&1; then
        getconf _NPROCESSORS_ONLN
    elif [ -n "${NUMBER_OF_PROCESSORS:-}" ]; then
        printf '%s\n' "$NUMBER_OF_PROCESSORS"
    else
        printf '4\n'
    fi
}

run_parallel_jobs() {
    _rp_max="$1" _rp_list="$2" _rp_fn="$3"
    case "$_rp_max" in
        ''|*[!0-9]*) _rp_max=1 ;;
    esac
    [ "$_rp_max" -ge 1 ] || _rp_max=1
    if [ "$_rp_max" -eq 1 ]; then
        while IFS= read -r _rp_item; do
            [ -n "$_rp_item" ] || continue
            "$_rp_fn" "$_rp_item" || return $?
        done < "$_rp_list"
        return 0
    fi
    _rp_pids="" _rp_count=0 _rp_fail=0
    while IFS= read -r _rp_item; do
        [ -n "$_rp_item" ] || continue
        ( "$_rp_fn" "$_rp_item" ) &
        _rp_pids="${_rp_pids:+$_rp_pids }$!"
        _rp_count=$((_rp_count + 1))
        if [ "$_rp_count" -ge "$_rp_max" ]; then
            _rp_head="${_rp_pids%% *}"
            if [ "$_rp_head" = "$_rp_pids" ]; then
                _rp_pids=""
            else
                _rp_pids="${_rp_pids#* }"
            fi
            _rp_count=$((_rp_count - 1))
            wait "$_rp_head" || _rp_fail=1
            if [ "$_rp_fail" != "0" ]; then
                for _rp_rest in $_rp_pids; do wait "$_rp_rest" || true; done
                return 1
            fi
        fi
    done < "$_rp_list"
    for _rp_rest in $_rp_pids; do
        wait "$_rp_rest" || _rp_fail=1
    done
    [ "$_rp_fail" = "0" ]
}
TAB=$(printf '\t'); CR=$(printf '\r')
run_win32() { if [ -n "${WIN32_RUNNER:-}" ]; then $WIN32_RUNNER "$@"; elif [ "$IS_WINDOWS" = "1" ]; then "$@"; else echo "error: Win32 tool requires WIN32_RUNNER on this host" >&2; exit 1; fi; }
run_host() {
    case "$1" in
        *.exe|*.EXE) if [ "$IS_WINDOWS" = "1" ]; then "$@"; else run_win32 "$@"; fi ;;
        *) "$@" ;;
    esac
}
run_dos() {
    _dp="$(host_path "$1")" || return; shift
    _dos_lock="$BUILD_DIR/tmp/dos.lock"
    while ! mkdir "$_dos_lock" 2>/dev/null; do sleep 0.05 2>/dev/null || sleep 1; done
    _dos_rc=0
    if [ -n "${DOS_RUNNER_BIN:-}" ]; then
        if "$DOS_RUNNER_BIN" ${DOS_RUNNER_ARGS:-} "$_dp" "$@"; then _dos_rc=0; else _dos_rc=$?; fi
    elif [ -n "${DOS_RUNNER:-}" ]; then
        if $DOS_RUNNER "$_dp" "$@"; then _dos_rc=0; else _dos_rc=$?; fi
    else
        rmdir "$_dos_lock" 2>/dev/null || true
        echo "error: DOS tool requires DOS_RUNNER or DOS_RUNNER_BIN" >&2; exit 1
    fi
    rmdir "$_dos_lock" 2>/dev/null || true
    return "$_dos_rc"
}
run_tool() { _os="$1"; shift; case "$_os" in dos) run_dos "$@" ;; host) run_host "$@" ;; *) run_win32 "$@" ;; esac; }
run_direct_cc() {
    _dc_os="$1"; shift
    if [ -n "${CC_RUNNER:-}" ]; then $CC_RUNNER "$@"
    elif [ "$_dc_os" = "irix" ]; then
        case "$(uname -s 2>/dev/null || echo unknown)" in
            IRIX*) "$@" ;;
            *) echo "error: SGI IRIX MIPS compiler ($1) requires CC_RUNNER (e.g. ido-static-recomp or a MIPS IRIX runner)" >&2; exit 1 ;;
        esac
    elif [ "$_dc_os" = "newsos" ]; then
        echo "error: Sony NEWS-OS MIPS compiler ($1) requires CC_RUNNER" >&2; exit 1
    elif [ "$_dc_os" = "direct" ] || [ "$_dc_os" = "host" ]; then
        "$@"
    else
        run_tool "$_dc_os" "$@"
    fi
}
run_external_tool() {
    _et_var="$1" _et_pers="$2"; shift 2; eval "_et_cmd=\${${_et_var}:-}"
    [ -n "$_et_cmd" ] || { echo "error: tool for $_et_pers requires $_et_var" >&2; exit 1; }
    $_et_cmd "$@"
}
str_sha256() {
    if command -v sha256sum >/dev/null 2>&1; then _sh_h=$(sha256sum)
    elif command -v shasum >/dev/null 2>&1; then _sh_h=$(shasum -a 256)
    else echo "error: sha256sum or shasum is required" >&2; exit 1; fi
    printf '%s\n' "${_sh_h%% *}"
}
cache_get() {
    [ -f "${1}.obj" ] && [ -f "${1}.meta" ] || return 1
    cp "${1}.obj" "$2" 2>/dev/null && cp "${1}.meta" "${2}.meta" 2>/dev/null
}
cache_put() {
    _cp_base="$1" _cp_wid="$2" _cp_obj="$3" _cp_meta="$4"
    [ -f "${_cp_base}.obj" ] && [ -f "${_cp_base}.meta" ] && return 0
    if cp "$_cp_obj" "${_cp_base}.obj.tmp.$$.${_cp_wid}" 2>/dev/null && \
       cp "$_cp_meta" "${_cp_base}.meta.tmp.$$.${_cp_wid}" 2>/dev/null && \
       mv -f "${_cp_base}.meta.tmp.$$.${_cp_wid}" "${_cp_base}.meta" 2>/dev/null && \
       mv -f "${_cp_base}.obj.tmp.$$.${_cp_wid}" "${_cp_base}.obj" 2>/dev/null; then
        return 0
    fi
    rm -f "${_cp_base}.obj.tmp.$$.${_cp_wid}" "${_cp_base}.meta.tmp.$$.${_cp_wid}" 2>/dev/null || true
    return 0
}
BUILD_DIR="${BUILD_DIR:-}" REPORT_DIR="" WANT_BUILDS=""
while [ "$#" -gt 0 ]; do
    case "$1" in
        -h|--help) usage; exit 0 ;;
        --build-dir) BUILD_DIR="$2"; shift 2 ;; --build-dir=*) BUILD_DIR="${1#*=}"; shift ;;
        --report) REPORT_DIR="$2"; shift 2 ;; --report=*) REPORT_DIR="${1#*=}"; shift ;;
        --jobs|-j) JOBS="$2"; shift 2 ;; --jobs=*) JOBS="${1#*=}"; shift ;; -j*) JOBS="${1#-j}"; shift ;;
        -*) echo "error: unknown option $1" >&2; usage >&2; exit 2 ;;
        *) WANT_BUILDS="$WANT_BUILDS $1"; shift ;;
    esac
done
ROOT="$(resolve_physical_dir .)"; [ -n "$BUILD_DIR" ] || BUILD_DIR="$ROOT/build-verify"
case "$BUILD_DIR" in -*) BUILD_DIR="./$BUILD_DIR" ;; esac
mkdir -p "$BUILD_DIR/tmp" "$BUILD_DIR/gen" "$BUILD_DIR/work" "$BUILD_DIR/out" "$BUILD_DIR/libobjs" "$BUILD_DIR/tool" "$BUILD_DIR/objcache"
JOBS="$(detect_jobs)"
BUILD_DIR="$(resolve_physical_dir "$BUILD_DIR")"; export TMPDIR="$(host_path "$BUILD_DIR/tmp")"
RUN_CACHE="$BUILD_DIR/tmp/run_$$"; rm -rf "$RUN_CACHE"; mkdir -p "$RUN_CACHE"; trap 'rm -rf "$RUN_CACHE"' EXIT
GEN_EPOCH=0; GEN_SIG=""
[ -n "${DOS_RUNNER_BIN:-}" ] || [ -n "${DOS_RUNNER:-}" ] || { echo "error: DOS period tools require DOS_RUNNER or DOS_RUNNER_BIN" >&2; exit 1; }
rm -rf "$BUILD_DIR/tmp/dos.lock"
kit_root_lines() {
    _last="$1"; shift; if [ "$#" -gt 0 ]; then printf '%s\n' "$@"; fi
    if [ -n "${PSYQ_ROOTS_LINES:-}" ]; then printf '%s\n' "$PSYQ_ROOTS_LINES"; else for _extra in ${PSYQ_ROOTS:-}; do printf '%s\n' "$_extra"; done; fi
    if [ -n "$_last" ]; then printf '%s\n' "$_last"; fi
}
find_tool() {
    _fname="$1" _want="$2" _kvar="$3"; shift 3; _listf="$BUILD_DIR/tmp/find_tool.list" _wrong=""
    while IFS= read -r _dir; do
        [ -n "$_dir" ] || continue
        if [ -f "$_dir" ]; then
            _pdir=$(resolve_physical_dir "$(dirname "$_dir")" 2>/dev/null) || continue
            _cand="$_pdir/$(basename "$_dir")"; _got=$(file_sha256 "$_cand")
            if [ "$_got" = "$_want" ]; then printf '%s\n' "$_cand"; return 0; fi; _wrong="$_wrong $_cand($_got)"; continue
        fi
        [ -d "$_dir" ] || continue; _dir=$(resolve_physical_dir "$_dir" 2>/dev/null) || continue
        find "$_dir" -type f -iname "$_fname" 2>/dev/null > "$_listf" || true
        while IFS= read -r _cand; do
            [ -n "$_cand" ] || continue; _got=$(file_sha256 "$_cand")
            if [ "$_got" = "$_want" ]; then printf '%s\n' "$_cand"; return 0; fi; _wrong="$_wrong $_cand($_got)"
        done < "$_listf"
    done <<KIT_ROOT_LINES
$(kit_root_lines "" "$@")
KIT_ROOT_LINES
    if [ -n "$_wrong" ]; then echo "error: $_fname expected sha256 $_want (set $_kvar), found:$_wrong" >&2
    else echo "error: $_fname (sha256 $_want) not found (set $_kvar, PSYQ_ROOTS_LINES or PSYQ_ROOTS)" >&2; fi; return 1
}
find_host_gnu_tool() {
    _label="$1" _kvar="$2" _avar="$3" _names="$4" _pnames="$5" _hint="$6"; shift 6
    _listf="$BUILD_DIR/tmp/find_gnu.list"
    for _val in "$@"; do
        [ -n "$_val" ] || continue
        if [ -f "$_val" ]; then
            _pdir=$(resolve_physical_dir "$(dirname "$_val")" 2>/dev/null) || continue
            printf '%s/%s\n' "$_pdir" "$(basename "$_val")"; return 0
        fi
        if [ -d "$_val" ]; then
            _dir=$(resolve_physical_dir "$_val" 2>/dev/null) || continue
            for _n in $_names; do
                for _sub in "" "/bin"; do
                    _cand="$_dir$_sub/$_n"
                    if [ -f "$_cand" ]; then
                        case "$_cand" in
                            *.exe|*.EXE) printf '%s\n' "$_cand"; return 0 ;;
                            *) [ -x "$_cand" ] && { printf '%s\n' "$_cand"; return 0; } ;;
                        esac
                    fi
                done
            done
            for _n in $_names; do
                find "$_dir" -type f -iname "$_n" 2>/dev/null > "$_listf" || true
                while IFS= read -r _cand; do
                    [ -n "$_cand" ] || continue
                    case "$_cand" in
                        *.exe|*.EXE) printf '%s\n' "$_cand"; return 0 ;;
                        *) [ -x "$_cand" ] && { printf '%s\n' "$_cand"; return 0; } ;;
                    esac
                done < "$_listf"
            done
        elif command -v "$_val" >/dev/null 2>&1; then
            command -v "$_val"; return 0
        fi
    done
    for _pn in $_pnames; do
        if command -v "$_pn" >/dev/null 2>&1; then
            command -v "$_pn"; return 0
        fi
    done
    while IFS= read -r _dir; do
        [ -n "$_dir" ] && [ -d "$_dir" ] || continue
        _dir=$(resolve_physical_dir "$_dir" 2>/dev/null) || continue
        for _n in $_names; do
            find "$_dir" -type f -iname "$_n" 2>/dev/null > "$_listf" || true
            while IFS= read -r _cand; do
                [ -n "$_cand" ] || continue
                case "$_cand" in
                    *.exe|*.EXE) printf '%s\n' "$_cand"; return 0 ;;
                    *) [ -x "$_cand" ] && { printf '%s\n' "$_cand"; return 0; } ;;
                esac
            done < "$_listf"
        done
    done <<KIT_ROOT_LINES
$(kit_root_lines "")
KIT_ROOT_LINES
    if [ -n "$_hint" ]; then
        echo "error: $_label not found (set $_kvar or $_avar, put $_pnames on PATH, or build from upstream GNU binutils via: sh $_hint)" >&2
    else
        echo "error: $_label not found (set $_kvar or $_avar, or put $_pnames on PATH)" >&2
    fi
    return 1
}
TOOL_ERR=0
if [ -n "${CPP_CYGNUS_2_7_2_970404:-}" ]; then
    TOOL_CPP_0=$(resolve_native_override CPP_CYGNUS_2_7_2_970404 "$CPP_CYGNUS_2_7_2_970404") && TOOLOS_CPP_0=host || TOOL_ERR=1
else
    TOOL_CPP_0=$(find_tool 'CPPPSX.EXE' '2eef12fc06c6f02844e2679d3fb42dab88886b84a1a7ca1fb01cc713c466c78d' PSYQ_4_1 "${PSYQ_4_1:-}") || TOOL_ERR=1
    TOOLOS_CPP_0=win32
fi
TOOL_ASMPSX_1=$(find_tool 'ASMPSX.EXE' '48dbf425831d4c7d7086e12ce6ab92c92770ebbea4d2939e0d0f8e8b2abfd74f' PSYQ_4_1 "${PSYQ_4_1:-}") || TOOL_ERR=1
TOOLOS_ASMPSX_1=win32
TOOL_DMPSX_2=$(find_tool 'DMPSX.EXE' 'd651d94d7a346d8e723436ce3264a5d3c29f52eb0874e8e4927811c38e8936a9' PSYQ_4_1 "${PSYQ_4_1:-}") || TOOL_ERR=1
TOOLOS_DMPSX_2=dos
TOOL_LINK_3=$(find_host_gnu_tool 'gnu-ld-2.9.1-ecoff-align4' GNU_LD_2_9_1_ECOFF_ALIGN4 GNU_LD 'mipsel-unknown-ecoff-ld mipsel-unknown-ecoff-ld.exe mipsel-sony-ecoff-ld mipsel-sony-ecoff-ld.exe ld ld.exe' 'mipsel-unknown-ecoff-ld mipsel-sony-ecoff-ld' 'config/gt/tools/build-gnu-ld-ecoff.sh' "${GNU_LD_2_9_1_ECOFF_ALIGN4:-}" "${GNU_LD:-}") || TOOL_ERR=1
TOOLOS_LINK_3=host
if [ -n "${CC1_CYGNUS_2_7_2_970404:-}" ]; then
    TOOL_CC1_4=$(resolve_native_override CC1_CYGNUS_2_7_2_970404 "$CC1_CYGNUS_2_7_2_970404") && TOOLOS_CC1_4=host || TOOL_ERR=1
else
    TOOL_CC1_4=$(find_tool 'CC1PSX.EXE' '17b0d9dc6a80b2aaec90f912bb442321ec8bc5cecaf7071f5bd187e1d6525d49' PSYQ_4_1 "${PSYQ_4_1:-}") || TOOL_ERR=1
    TOOLOS_CC1_4=win32
fi
TOOL_CC_5=$(find_tool 'cc' 'b4e1567a86ef8bf909ba5cc46052525255c22756fba187d30a6ac04daa12ec4c' IDO "${IDO:-}") || TOOL_ERR=1
TOOLOS_CC_5=irix
TOOL_AS_6=$(find_tool 'ASPSX.EXE' '44103a7e64432095d0795e434232aa8deabeade393063f56e00ce0d329382df7' PSYQ_4_1 "${PSYQ_4_1:-}") || TOOL_ERR=1
TOOLOS_AS_6=win32
T_GNU_AS=$(find_host_gnu_tool 'gnu-as-2.8.1-ecoff-align4' GNU_AS_2_8_1_ECOFF_ALIGN4 GNU_AS 'mipsel-unknown-ecoff-as mipsel-unknown-ecoff-as.exe mipsel-sony-ecoff-as mipsel-sony-ecoff-as.exe as as.exe' 'mipsel-unknown-ecoff-as mipsel-sony-ecoff-as' '' "${GNU_AS_2_8_1_ECOFF_ALIGN4:-}" "${GNU_AS:-}") || TOOL_ERR=1
[ "$TOOL_ERR" = "0" ] || { echo "error: one or more required tools are missing or mismatched" >&2; exit 1; }
T_CPP="$TOOL_CPP_0"; T_CPP_OS="$TOOLOS_CPP_0"; T_DMPSX="$TOOL_DMPSX_2"; T_DMPSX_OS="$TOOLOS_DMPSX_2"; T_LINK="$TOOL_LINK_3"; T_LINK_OS="$TOOLOS_LINK_3"
T_ASMPSX="$TOOL_ASMPSX_1"
eval "PRIMARY_KIT=\${PSYQ_4_1:-}"; INCLUDE_KIT=''
find_sdk_subdir() {
    _sd_subs="$1"; shift
    while IFS= read -r _root; do
        [ -n "$_root" ] && [ -d "$_root" ] || continue; _root=$(resolve_physical_dir "$_root" 2>/dev/null) || continue
        for _sub in $_sd_subs; do if [ -d "$_root/$_sub" ] && resolve_physical_dir "$_root/$_sub" 2>/dev/null; then return 0; fi; done
    done <<KIT_ROOT_LINES
$(kit_root_lines "" "$@")
KIT_ROOT_LINES
    return 1
}
SDK_INC=$(find_sdk_subdir "PSX/INCLUDE psx/include INCLUDE include" "$INCLUDE_KIT" "$PRIMARY_KIT") || { echo "error: PSX/INCLUDE not found ($PRIMARY_KIT_VAR)" >&2; exit 1; }
HDR_ERR=0
while read -r _hsha _hrel; do
    [ -n "$_hsha" ] || continue; _hfile="$SDK_INC/$_hrel"; [ -f "$_hfile" ] || _hfile="$SDK_INC/$(printf '%s' "$_hrel" | tr '[:upper:]' '[:lower:]')"
    if [ ! -f "$_hfile" ]; then echo "error: missing SDK header $_hrel in $SDK_INC" >&2; HDR_ERR=1; continue; fi
    _got=$(file_sha256 "$_hfile"); [ "$_got" = "$_hsha" ] || { echo "error: SDK header $_hrel sha256 $_got != $_hsha" >&2; HDR_ERR=1; }
done < "$ROOT/$CONFIG_DIR/headers.sha256"
[ "$HDR_ERR" = "0" ] || exit 1; echo "Verified tools and SDK headers."
find_kit_lib() {
    _file="$1" _want="$2" _stem="${1%.*}" _listf="$BUILD_DIR/tmp/find_lib.list" _wrong=""
    while IFS= read -r _dir; do
        [ -n "$_dir" ] && [ -d "$_dir" ] || continue; _dir=$(resolve_physical_dir "$_dir" 2>/dev/null) || continue
        find "$_dir" -type f \( -iname "$_file" -o -iname "${_stem}.a" -o -iname "${_stem}.lib" \) 2>/dev/null > "$_listf" || true
        while IFS= read -r _cand; do
            [ -n "$_cand" ] || continue; _got=$(file_sha256 "$_cand")
            if [ "$_got" = "$_want" ]; then printf '%s\n' "$_cand"; return 0; fi
            _wrong="$_wrong $_cand($_got)"
        done < "$_listf"
    done <<KIT_ROOT_LINES
$(kit_root_lines "${LIB_DIR:-}" "${PSYQ_4_1:-}" "${IDO:-}")
KIT_ROOT_LINES
    if [ -n "$_wrong" ]; then echo "error: kit library $_file expected $_want, found:$_wrong" >&2
    else echo "error: kit library $_file (sha256 $_want) not found (set PSYQ_ROOTS_LINES, PSYQ_ROOTS or LIB_DIR)" >&2; fi
    return 1
}
BUILD_TOOL=$(ensure_host_tool "$ROOT/$CONFIG_DIR/build_tool.c" "$BUILD_DIR/tool/build_tool")
OBJCACHE_VER="v1:$(cat "${BUILD_TOOL}.sha256")"
inspect_sn_obj() { "$BUILD_TOOL" inspect-sn-obj "$(tool_path "$1")"; }
ecoff_to_exe() { "$BUILD_TOOL" ecoff-to-exe "$(tool_path "$1")" "$(tool_path "$2")" "$3" "${4:-psx-exe}"; }
gnu_stage_group_archive() { "$BUILD_TOOL" stage-group-archive "$(tool_path "$1")" "$(tool_path "$2")" "$3"; }
materialize_assets() {
    _prog="$1" _exe="$2" _fmt="${3:-psx-exe}" _load="${4:-0}"
    [ -f "$ROOT/$CONFIG_DIR/assets.tsv" ] || return 0
    awk -F '\t' -v p="$_prog" '!/^#/ && $1!="include" && NF>=10 && $4==p { gsub(/\r/, ""); print $1 "\t" $5 "\t" $6 "\t" $8 "\t" $10 }' "$ROOT/$CONFIG_DIR/assets.tsv" > "$BUILD_DIR/tmp/assets.list"
    while IFS="$TAB" read -r _inc _addr _sz _asha _layout; do
        [ -n "$_inc" ] || continue; mkdir -p "$BUILD_DIR/gen/$(dirname "$_inc")"
        "$BUILD_TOOL" extract-ps1-asset "$(tool_path "$_exe")" "$_fmt" "${_load:-0}" "$_addr" "$_sz" "$_asha" "$_layout" "$(tool_path "$BUILD_DIR/gen/$_inc")"
    done < "$BUILD_DIR/tmp/assets.list"
    _ma_sig=$(file_sha256 "$BUILD_DIR/tmp/assets.list")
    if [ "$_ma_sig" != "$GEN_SIG" ]; then GEN_EPOCH=$((GEN_EPOCH + 1)); GEN_SIG="$_ma_sig"; fi
}
gnu_input_lists() {
    awk -F '\t' 'NR>1 && $1=="obj" { gsub(/\r/, ""); print $4 }' "$ROOT/$CONFIG_DIR/link/$1.inputs.tsv" > "$2/includes.list"
    awk -F '\t' 'NR>1 && $1=="lib" { gsub(/\r/, ""); print $4 }' "$ROOT/$CONFIG_DIR/link/$1.inputs.tsv" > "$2/inclibs.list"
}
gnu_link() {
    _g_os="$1" _g_ld="$2" _g_prog="$3" _g_tsv="$ROOT/$CONFIG_DIR/link/${3}.gnu.tsv" _g_in="$ROOT/$CONFIG_DIR/link/${3}.inputs.tsv" _g_argv=""
    _g_flags=$(awk -F '\t' '$1=="flags" { gsub(/\r/, ""); print $2; exit }' "$_g_tsv")
    _g_groups=$(awk -F '\t' '$1=="groups" { gsub(/\r/, ""); print $2; exit }' "$_g_tsv")
    if [ -f "$ROOT/$CONFIG_DIR/link/${_g_prog}.ld" ]; then cp "$ROOT/$CONFIG_DIR/link/${_g_prog}.ld" layout.ld; fi
    while IFS="$TAB" read -r _gi_kind _gi_grp _gi_idx _gi_path; do
        case "$_gi_kind" in ''|kind) continue ;; esac
        if [ "${_g_groups:-1}" -ge 2 ]; then
            if [ "$_gi_kind" = "obj" ]; then mv "o${_gi_idx}.obj" "g${_gi_grp}_o${_gi_idx}.obj"; _g_argv="$_g_argv g${_gi_grp}_o${_gi_idx}.obj"
            else gnu_stage_group_archive "l${_gi_idx}.a" "g${_gi_grp}_l${_gi_idx}.a" "$_gi_grp" || return 1; _g_argv="$_g_argv g${_gi_grp}_l${_gi_idx}.a"; fi
        elif [ "$_gi_kind" = "obj" ]; then _g_argv="$_g_argv o${_gi_idx}.obj"
        else _g_argv="$_g_argv l${_gi_idx}.a"; fi
    done < "$_g_in"
    eval "set -- $_g_flags -Map out.map -o out.ecoff $_g_argv"; run_tool "$_g_os" "$_g_ld" "$@"
}
H_GEN="$(host_path "$BUILD_DIR/gen")"; H_SDK="$(host_path "$SDK_INC")"
compile_c() {
    _src="$1" _out="$2" _cc1="$3" _cc1os="$4" _cflags="$5" _as="$6" _asos="$7" _div="$8" _pflag="$9"
    shift 9; _def="$1" _hinc="$2" _w="$3"; _wid="${_w##*/}"
    _lang="-lang-c" _input="in.i" _pp="-D__GNUC__=2 -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D__CHAR_UNSIGNED__ -D_LANGUAGE_C -DLANGUAGE_C"
    if [ "${4:-c}" = "cxx" ]; then _lang="-lang-c++"; _input="unit.ii"; _pp="$R_CXX_PP"; fi
    _cc1_k="$_cc1" _as_k="$_as"
    case "$_cc1os" in external:*|external-cc:*) eval "_cc1_k=\"\$_cc1:\${${_cc1}:-}\"" ;; esac
    case "$_asos" in external:*) eval "_as_k=\"\$_as:\${${_as}:-}\"" ;; esac
    _rkey=$(printf '%s\n' "c" "$_src" "$_cc1_k" "$_cc1os" "$_cflags" "$_as_k" "$_asos" "$_div" "$_pflag" "$_def" "$_hinc" "$_lang" "$_pp" "${T_CPP:-}" "${T_CPP_OS:-}" "${T_DMPSX:-}" "${T_DMPSX_OS:-}" "${R_ASFLAGS:-}" "${T_GNU_AS:-${GNU_AS:-}}" "${GEN_EPOCH:-0}" | str_sha256)
    if cache_get "$RUN_CACHE/r_${_rkey}" "$_out"; then return 0; fi
    rm -rf "$_w" && mkdir -p "$_w"; _sdir="$(host_path "$(dirname "$_src")")"
    _gflag=""; for _cf in $_cflags; do case "$_cf" in -G[0-9]*) case "${_cf#-G}" in *[!0-9]*) ;; *) _gflag="$_cf" ;; esac ;; esac; done
    _opt_def=""; case " $_cflags " in *" -O0 "*) ;; *) _opt_def="-D__OPTIMIZE__" ;; esac
    [ "${4:-c}" != "cxx" ] || _opt_def=""
    _dflag=""; [ "$_def" = "-" ] || for _d in $_def; do _dflag="$_dflag -D$_d"; done
    _divflag=""; [ "$_div" = "no" ] && _divflag="-0"; _as_p=""; [ "$_pflag" = "yes" ] && _as_p="-P"
    (
        cd "$_w"; _hw="$(host_path "$_w")"; export TMPDIR="$_hw" TMP="$_hw" TEMP="$_hw"
        case "$_cc1os" in
            direct|direct:*)
                run_direct_cc "${_cc1os#direct:}" "$_cc1" -c $_cflags $_dflag "-I${_sdir}" "-I${_hinc}" "-I${H_GEN}" "-I${H_SDK}" "$_src" -o "out.obj"
                : > "out.meta"; cache_put "$RUN_CACHE/r_${_rkey}" "$_wid" "out.obj" "out.meta"
                cp "out.obj" "$_out"; cp "out.meta" "${_out}.meta"; exit 0
                ;;
        esac
        case "$_cc1os" in external-cc:*) run_external_tool "$_cc1" "${_cc1os#external-cc:}" -c $_cflags $_dflag "-I${_sdir}" "-I${_hinc}" "-I${H_GEN}" "-I${H_SDK}" "$_src" -o "out.obj"; : > "out.meta"; cache_put "$RUN_CACHE/r_${_rkey}" "$_wid" "out.obj" "out.meta"; cp "out.obj" "$_out"; cp "out.meta" "${_out}.meta"; exit 0 ;; esac
        run_tool "$T_CPP_OS" "$T_CPP" -undef "$_lang" $_pp $_opt_def $_dflag "-I${_sdir}/" "-I${_hinc}/" "-I${H_GEN}/" "-I${H_SDK}/" "$(host_path "$_src")" "$_input"
        _isha=$(file_sha256 "$_input")
        _pkey=$(printf '%s\n' "c" "${OBJCACHE_VER:-v1}" "$_isha" "$_cc1_k" "$_cc1os" "$_cflags" "$_as_k" "$_asos" "$_div" "$_pflag" "$_lang" "${T_DMPSX:-}" "${T_DMPSX_OS:-}" "${R_ASFLAGS:-}" "${T_GNU_AS:-${GNU_AS:-}}" | str_sha256)
        _pbase="$BUILD_DIR/objcache/p_${_pkey}"
        if cache_get "$_pbase" "$_out"; then
            cache_put "$RUN_CACHE/r_${_rkey}" "$_wid" "$_out" "${_out}.meta"
            exit 0
        fi
        case "$_cc1os" in
            external:*) run_external_tool "$_cc1" "${_cc1os#external:}" -quiet $_cflags "$_input" -o "in.s" ;;
            *) run_tool "$_cc1os" "$_cc1" -quiet $_cflags "$_input" -o "in.s" ;;
        esac
        if [ "$_asos" = "gnu-as" ]; then run_tool host "$T_GNU_AS" -EL -mips1 $_gflag ${R_ASFLAGS:-} "in.s" -o "out.obj"; : > "out.meta"; cache_put "$_pbase" "$_wid" "out.obj" "out.meta"; cache_put "$RUN_CACHE/r_${_rkey}" "$_wid" "out.obj" "out.meta"; cp "out.obj" "$_out"; cp "out.meta" "${_out}.meta"; exit 0; fi
        case "$_asos" in external:*) run_external_tool "$_as" "${_asos#external:}" -EL -mips1 $_gflag "in.s" -o "out.obj"; : > "out.meta"; cache_put "$_pbase" "$_wid" "out.obj" "out.meta"; cache_put "$RUN_CACHE/r_${_rkey}" "$_wid" "out.obj" "out.meta"; cp "out.obj" "$_out"; cp "out.meta" "${_out}.meta"; exit 0 ;; esac
        run_tool "$_asos" "$_as" -q $_as_p $_gflag $_divflag "in.s" -o "out.obj"
        inspect_sn_obj "out.obj" > "out.meta"
        if [ -n "$T_DMPSX" ] && grep -q '^PLACEHOLDER' "out.meta"; then run_tool "$T_DMPSX_OS" "$T_DMPSX" "out.obj" -b >/dev/null; inspect_sn_obj "out.obj" > "out.meta"; fi
        cache_put "$_pbase" "$_wid" "out.obj" "out.meta"
        cache_put "$RUN_CACHE/r_${_rkey}" "$_wid" "out.obj" "out.meta"
        cp "out.obj" "$_out"; cp "out.meta" "${_out}.meta"
    )
}
assemble_s() {
    _src="$1" _out="$2" _as="$3" _asos="$4" _cflags="$5" _div="$6" _pflag="$7" _def="$8" _hinc="$9"; shift 9; _w="$1"; _wid="${_w##*/}"
    _as_k="$_as"
    case "$_asos" in external:*) eval "_as_k=\"\$_as:\${${_as}:-}\"" ;; esac
    _rkey=$(printf '%s\n' "s" "$_src" "$_as_k" "$_asos" "$_cflags" "$_div" "$_pflag" "$_def" "$_hinc" "${T_CPP:-}" "${T_CPP_OS:-}" "${T_ASMPSX:-}" "${T_DMPSX:-}" "${T_DMPSX_OS:-}" "${R_ASFLAGS:-}" "${T_GNU_AS:-${GNU_AS:-}}" "${GEN_EPOCH:-0}" | str_sha256)
    if cache_get "$RUN_CACHE/r_${_rkey}" "$_out"; then return 0; fi
    rm -rf "$_w" && mkdir -p "$_w"; _sdir="$(host_path "$(dirname "$_src")")"
    _gflag=""; for _cf in $_cflags; do case "$_cf" in -G[0-9]*) case "${_cf#-G}" in *[!0-9]*) ;; *) _gflag="$_cf" ;; esac ;; esac; done
    _opt_def=""; case " $_cflags " in *" -O0 "*) ;; *) _opt_def="-D__OPTIMIZE__" ;; esac
    _divflag=""; [ "$_div" = "no" ] && _divflag="-0"; _as_p=""; [ "$_pflag" = "yes" ] && _as_p="-P"
    (
        cd "$_w"; _hw="$(host_path "$_w")"; export TMPDIR="$_hw" TMP="$_hw" TEMP="$_hw"
        cp "$_src" "raw.s"; _in="raw.s"
        if grep -Eq '^[[:space:]]*#[[:space:]]*(include|define|undef|if|ifdef|ifndef|elif|else|endif)\b' "raw.s"; then
            _dflag=""; [ "$_def" = "-" ] || for _d in $_def; do _dflag="$_dflag -D$_d"; done
            run_tool "$T_CPP_OS" "$T_CPP" -undef -lang-asm -traditional -P -D__GNUC__=2 -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D__CHAR_UNSIGNED__ -D_LANGUAGE_ASSEMBLY -DLANGUAGE_ASSEMBLY $_opt_def $_dflag "-I${_sdir}/" "-I${_hinc}/" "-I${H_GEN}/" "-I${H_SDK}/" "raw.s" "pp.s"
            _in="pp.s"
        fi
        _use_asmpsx=0; _eflag=""; _raw_inc=0; _inc_ctx=""; _pdir="$BUILD_DIR/objcache"
        if [ -n "$T_ASMPSX" ] && ! grep -Eiq '^[[:space:]]*\.globl\b' "$_in"; then
            _use_asmpsx=1
            [ "$_def" = "-" ] || for _d in $_def; do case "$_d" in *=*) _eflag="${_eflag:+$_eflag }/e $_d" ;; *) _eflag="${_eflag:+$_eflag }/e ${_d}=1" ;; esac; done
            if grep -Eiq '^[[:space:]]*#?[[:space:]]*include\b' "raw.s"; then _raw_inc=1; _inc_ctx="$_sdir|$_hinc|$_def"; fi
        fi
        if grep -Eiq '(^|[[:space:]:])\.?(include|incbin)([^[:alnum:]_]|$)' "$_in"; then
            _inc_ctx="$_sdir|$_hinc|$_def|${GEN_EPOCH:-0}"
            _pdir="$RUN_CACHE"
        fi
        _isha=$(file_sha256 "$_in")
        _pkey=$(printf '%s\n' "s" "${OBJCACHE_VER:-v1}" "$_isha" "$_as_k" "$_asos" "$_gflag" "$_div" "$_pflag" "$_use_asmpsx" "$_eflag" "$_raw_inc" "$_inc_ctx" "${T_ASMPSX:-}" "${T_DMPSX:-}" "${T_DMPSX_OS:-}" "${R_ASFLAGS:-}" "${T_GNU_AS:-${GNU_AS:-}}" | str_sha256)
        _pbase="$_pdir/p_${_pkey}"
        if cache_get "$_pbase" "$_out"; then
            cache_put "$RUN_CACHE/r_${_rkey}" "$_wid" "$_out" "${_out}.meta"
            exit 0
        fi
        if [ "$_use_asmpsx" = "0" ]; then
            if [ "$_asos" = "gnu-as" ]; then run_tool host "$T_GNU_AS" -EL -mips1 $_gflag ${R_ASFLAGS:-} "$_in" -o "out.obj"; : > "out.meta"; cache_put "$_pbase" "$_wid" "out.obj" "out.meta"; cache_put "$RUN_CACHE/r_${_rkey}" "$_wid" "out.obj" "out.meta"; cp "out.obj" "$_out"; cp "out.meta" "${_out}.meta"; exit 0; fi
            case "$_asos" in external:*) run_external_tool "$_as" "${_asos#external:}" -EL -mips1 $_gflag "$_in" -o "out.obj"; : > "out.meta"; cache_put "$_pbase" "$_wid" "out.obj" "out.meta"; cache_put "$RUN_CACHE/r_${_rkey}" "$_wid" "out.obj" "out.meta"; cp "out.obj" "$_out"; cp "out.meta" "${_out}.meta"; exit 0 ;; esac
        fi
        if [ "$_use_asmpsx" = "0" ]; then
            run_tool "$_asos" "$_as" -q $_as_p $_gflag $_divflag "$_in" -o "out.obj"; inspect_sn_obj "out.obj" > "out.meta"
            if [ -n "$T_DMPSX" ] && grep -q '^PLACEHOLDER' "out.meta"; then run_tool "$T_DMPSX_OS" "$T_DMPSX" "out.obj" -b >/dev/null; inspect_sn_obj "out.obj" > "out.meta"; fi
        else
            printf '/l /q %s /j %s /j %s /j %s /j %s %s,out.obj\r\n' "$_eflag" "$_sdir" "$_hinc" "$H_GEN" "$H_SDK" "$_in" > "asmpsx.rsp"
            run_win32 "$T_ASMPSX" "@asmpsx.rsp"; inspect_sn_obj "out.obj" > "out.meta"
            if [ -n "$T_DMPSX" ] && [ "$_raw_inc" = "1" ] && grep -q '^PLACEHOLDER' "out.meta"; then run_tool "$T_DMPSX_OS" "$T_DMPSX" "out.obj" -b >/dev/null; inspect_sn_obj "out.obj" > "out.meta"; fi
        fi
        cache_put "$_pbase" "$_wid" "out.obj" "out.meta"
        cache_put "$RUN_CACHE/r_${_rkey}" "$_wid" "out.obj" "out.meta"
        cp "out.obj" "$_out"; cp "out.meta" "${_out}.meta"
    )
}
set_recipe_var() { case "$2" in TOOL:*) eval "$1=\"\$TOOL_${2#TOOL:}\"" ;; TOOLOS:*) eval "$1=\"\$TOOLOS_${2#TOOLOS:}\"" ;; ENV:*) eval "$1=\${2#ENV:}" ;; LIT:*) eval "$1=\${2#LIT:}" ;; -) eval "$1=''" ;; *) eval "$1=\$2" ;; esac; }
lookup_recipe() {
    _lr_scope="$1" _lr_key="$2" _lr_glob="${3:-0}"
    while IFS="$TAB" read -r _r_sc _r_pat _r_cc _r_ccos _r_cf _r_as _r_asos _r_div _r_pf _r_asf _r_cxx _r_cxxos _r_cxxf _r_cxxpp; do
        [ "$_r_sc" = "$_lr_scope" ] || continue; _r_cxxpp="${_r_cxxpp%"$CR"}" _lr_hit=0
        if [ "$_lr_glob" = "1" ]; then case "$_r_pat" in *'*'*|*'?'*|*'['*) case "$_lr_key" in $_r_pat) _lr_hit=1 ;; esac ;; *) if [ "$_lr_key" = "$_r_pat" ]; then _lr_hit=1; fi ;; esac
        elif [ "$_lr_key" = "$_r_pat" ]; then _lr_hit=1; fi
        if [ "$_lr_hit" = "1" ]; then
            set_recipe_var R_CC1 "$_r_cc"; set_recipe_var R_CC1OS "$_r_ccos"; set_recipe_var R_CFLAGS "$_r_cf"; set_recipe_var R_AS "$_r_as"; set_recipe_var R_ASOS "$_r_asos"; R_DIV="$_r_div"; R_PFLAG="$_r_pf"
            set_recipe_var R_ASFLAGS "$_r_asf"; set_recipe_var R_CXX "$_r_cxx"; set_recipe_var R_CXXOS "$_r_cxxos"; set_recipe_var R_CXX_FLAGS "$_r_cxxf"; set_recipe_var R_CXX_PP "$_r_cxxpp"; return 0
        fi
    done < "$ROOT/$CONFIG_DIR/link/recipes.tsv"
    return 1
}
select_program_recipe() { lookup_recipe program "$1" 0 || lookup_recipe default '*' 0; }
select_unit_recipe() { lookup_recipe unit "$2" 1 || select_program_recipe "$1"; }
find_orig_exe() {
    _evar="$1" _ename="$2" _eself="$3" _expected="$4"
    if [ -n "$_eself" ]; then
        [ -f "$_eself" ] || { echo "error: $_evar does not name a file: $_eself" >&2; return 1; }
        _ssha=$(file_sha256 "$_eself"); [ "$_ssha" = "$_expected" ] || { echo "error: $_evar sha256 $_ssha != $_expected" >&2; return 1; }
        printf '%s\n' "$_eself"; return 0
    fi
    if [ -n "${ORIG_DIR:-}" ] && [ -d "$ORIG_DIR" ]; then
        find "$ORIG_DIR" -type f -iname "$_ename" 2>/dev/null > "$BUILD_DIR/tmp/find_exe.list" || true
        while IFS= read -r _cand; do
            if [ -n "$_cand" ] && [ "$(file_sha256 "$_cand")" = "$_expected" ]; then printf '%s\n' "$_cand"; return 0; fi
        done < "$BUILD_DIR/tmp/find_exe.list"
    fi
    echo "error: retail $_ename with sha256 $_expected not found (set $_evar or ORIG_DIR)" >&2; return 1
}
table_has_program() { awk -F '\t' -v col="$2" -v fields="$3" -v p="$4" '!/^#/ && NF>=fields && $col==p { f=1; exit } END { exit !f }' "$1"; }
compile_program_unit() (
    _u_idx="${1%%"$TAB"*}" _relobj="${1#*"$TAB"}"; _relobj="${_relobj%"$CR"}" _stem="${_relobj%.obj}"
    _objsin="$_cur_objsin" _dst="$_cur_ldir/o${_u_idx}.obj" _wdir="$_cur_ldir/u_${_u_idx}" _udef="$_cur_def"
    _upref="${_objsin}/"; [ "$_objsin" = "." ] && _upref=""
    case "$_stem" in lib/*) if [ "$_cur_ldef" != "-" ] && [ -n "$_cur_ldef" ]; then if [ "$_udef" = "-" ] || [ -z "$_udef" ]; then _udef="$_cur_ldef"; else _udef="$_udef $_cur_ldef"; fi; fi ;; esac
    if [ -f "$ROOT/$_objsin/${_stem}.c" ]; then
        [ "$HAS_UNIT_RECIPES" = "1" ] && select_unit_recipe "$_cur_prog" "${_upref}${_stem}.c"
        compile_c "$ROOT/$_objsin/${_stem}.c" "$_dst" "$R_CC1" "$R_CC1OS" "$R_CFLAGS" "$R_AS" "$R_ASOS" "$R_DIV" "$R_PFLAG" "$_udef" "$_cur_hinc" "$_wdir"
    elif [ -f "$ROOT/$_objsin/${_stem}.cpp" ]; then
        [ "$HAS_UNIT_RECIPES" = "1" ] && select_unit_recipe "$_cur_prog" "${_upref}${_stem}.cpp"
        [ -n "$R_CXX" ] && [ "$R_ASOS" = "gnu-as" ] || { echo "error: no pinned GNU C++ recipe for $_cur_prog: ${_upref}${_stem}.cpp" >&2; exit 1; }
        compile_c "$ROOT/$_objsin/${_stem}.cpp" "$_dst" "$R_CXX" "$R_CXXOS" "$R_CXX_FLAGS" "$R_AS" "$R_ASOS" "$R_DIV" "$R_PFLAG" "$_udef" "$_cur_hinc" "$_wdir" cxx
    elif [ -f "$ROOT/$_objsin/${_stem}.s" ]; then
        [ "$HAS_UNIT_RECIPES" = "1" ] && select_unit_recipe "$_cur_prog" "${_upref}${_stem}.s"
        assemble_s "$ROOT/$_objsin/${_stem}.s" "$_dst" "$R_AS" "$R_ASOS" "$R_CFLAGS" "$R_DIV" "$R_PFLAG" "$_udef" "$_cur_hinc" "$_wdir"
    else echo "error: missing source for $_objsin/$_stem" >&2; exit 1; fi
)
build_program() {
    _prog="$1" _exename="$2" _evar="$3" _eself="$4" _cmdfile="$5" _objsin="$6" _hdrsin="$7" _def="$8" _wantsha="$9"; shift 9
    _marker="$1" _bname="$2" _blink="$3" _blinkos="$4" _bcorder="$5" _bbwalk="$6" _outsub="$7" _ldef="$8" _fmt="$9"; shift 9; _load="${1:-}"
    if [ -n "$WANT_BUILDS" ]; then
        _want_ok=0; case " $WANT_BUILDS " in *" $_prog "*|*" $_exename "*) _want_ok=1 ;; esac
        if [ "$_want_ok" = "0" ] && [ "$_bname" != "-" ]; then case " $WANT_BUILDS " in *" $_bname "*) _want_ok=1 ;; esac; fi
        [ "$_want_ok" = "1" ] || return 0
    fi
    echo "Building $_prog ($_exename)..."
    _exe_in="" _use_assets=0 _use_stated=0
    if [ "$HAS_ASSETS" = "1" ]; then [ -r "$ROOT/$CONFIG_DIR/assets.tsv" ] || { echo "error: missing assets.tsv" >&2; exit 1; }; if table_has_program "$ROOT/$CONFIG_DIR/assets.tsv" 4 10 "$_prog"; then _use_assets=1; fi; fi
    if [ "$HAS_STATED" = "1" ]; then [ -r "$ROOT/$CONFIG_DIR/stated.tsv" ] || { echo "error: missing stated.tsv" >&2; exit 1; }; if table_has_program "$ROOT/$CONFIG_DIR/stated.tsv" 1 9 "$_prog"; then _use_stated=1; fi; fi
    if [ "$_use_assets" = "1" ] || [ "$_use_stated" = "1" ]; then _exe_in=$(find_orig_exe "$_evar" "$_exename" "$_eself" "$_wantsha"); fi
    if [ "$_use_assets" = "1" ]; then materialize_assets "$_prog" "$_exe_in" "$_fmt" "$_load"; fi
    _hinc="$(host_path "$ROOT/$_hdrsin")"; select_program_recipe "$_prog"
    _ldir="$BUILD_DIR/link_${_prog}"; rm -rf "$_ldir" && mkdir -p "$_ldir"
    gnu_input_lists "$_prog" "$_ldir"
    awk 'NF { printf "%d\t%s\n", n++, $0 }' "$_ldir/includes.list" > "$_ldir/units.list"
    _oi=$(wc -l < "$_ldir/units.list" | tr -d ' \r\n')
    _cur_prog="$_prog" _cur_ldir="$_ldir" _cur_objsin="$_objsin" _cur_hinc="$_hinc" _cur_def="$_def" _cur_ldef="$_ldef"
    run_parallel_jobs "$JOBS" "$_ldir/units.list" compile_program_unit
    _li=0 _kit_libs=0
    while IFS= read -r _rellib; do
        [ -n "$_rellib" ] || continue; _lfile=$(basename "$_rellib" | tr '[:lower:]' '[:upper:]') _lname="${_lfile%.LIB}"
        if [ "$BUILD_MODE" = "full-source" ] || [ -f "$BUILD_DIR/libobjs/$_lfile" ]; then cp "$BUILD_DIR/libobjs/$_lfile" "$_ldir/l${_li}.a"
        else
            _lrow=$(awk -F '\t' -v p="program $_prog" -v l="$_lname" '!/^#/ && $1==p && $2==l { gsub(/\r/, ""); print $4 "\t" $5; exit }' "$ROOT/$CONFIG_DIR/libraries.tsv")
            [ -n "$_lrow" ] || [ "$_bname" = "-" ] || _lrow=$(awk -F '\t' -v b="$_bname" -v l="$_lname" '!/^#/ && $1==b && $2==l { gsub(/\r/, ""); print $4 "\t" $5; exit }' "$ROOT/$CONFIG_DIR/libraries.tsv")
            [ -n "$_lrow" ] || _lrow=$(awk -F '\t' -v l="$_lname" '!/^#/ && $1=="-" && $2==l && $8=="-" { gsub(/\r/, ""); print $4 "\t" $5; exit }' "$ROOT/$CONFIG_DIR/libraries.tsv")
            _kpath=$(find_kit_lib "$(printf '%s\n' "$_lrow" | cut -f1)" "$(printf '%s\n' "$_lrow" | cut -f2)")
            _kit_libs=$((_kit_libs + 1)); cp "$_kpath" "$_ldir/l${_li}.a"
        fi
        _li=$((_li + 1))
    done < "$_ldir/inclibs.list"
    _outpath="$BUILD_DIR/out/${_outsub:+${_outsub}/}$_exename"; mkdir -p "$(dirname "$_outpath")"
    ( cd "$_ldir" && if ! gnu_link "$_blinkos" "$_blink" "$_prog" > "ld.log" 2>&1; then cat "ld.log" >&2; exit 1; fi )
    ecoff_to_exe "$_ldir/out.ecoff" "$_ldir/out.psx" "$_marker" "$_fmt" || { echo "error: $_prog ($_exename): invalid linked ECOFF" >&2; exit 1; }
    "$BUILD_TOOL" pslz-words "$(tool_path "$_ldir/out.psx")"
    _gotsha=$(file_sha256 "$_ldir/out.psx")
    [ "$_gotsha" = "$_wantsha" ] || { echo "error: $_prog ($_exename) sha256 mismatch: got $_gotsha, expected $_wantsha (unpacked PSLZ image)" >&2; exit 1; }
    mv "$_ldir/out.psx" "$_outpath"
    printf '%s\t%s\n' "$_prog" "$_outpath" >> "$BUILD_DIR/tmp/built_progs.tsv"
    echo "  $_prog ($_exename): $_gotsha OK ($_oi units; $_kit_libs kit libraries)"; VERIFIED=$((VERIFIED + 1))
}
: > "$BUILD_DIR/tmp/built_progs.tsv"
VERIFIED=0
while IFS="$TAB" read -r _p_prog _p_exe _p_evar _p_cmd _p_objs _p_hdrs _p_def _p_sha _p_marker _p_bname _p_linkid _p_corder _p_bwalk _p_outsub _p_ldef _p_fmt _p_load; do
    case "$_p_prog" in ''|'#'*|program) continue ;; esac
    _p_load="${_p_load%"$CR"}"
    eval "_p_eself=\"\${${_p_evar}:-}\""
    [ "$_p_marker" = "-" ] && _p_marker=""; [ "$_p_corder" = "-" ] && _p_corder=""; [ "$_p_outsub" = "-" ] && _p_outsub=""; [ "$_p_load" = "-" ] && _p_load=""
    if [ "$_p_linkid" = "-" ]; then _p_link="$T_LINK"; _p_linkos="$T_LINK_OS"
    else eval "_p_link=\"\$TOOL_${_p_linkid}\"; _p_linkos=\"\$TOOLOS_${_p_linkid}\""; fi
    build_program "$_p_prog" "$_p_exe" "$_p_evar" "$_p_eself" "$_p_cmd" "$_p_objs" "$_p_hdrs" "$_p_def" "$_p_sha" "$_p_marker" "$_p_bname" "$_p_link" "$_p_linkos" "$_p_corder" "$_p_bwalk" "$_p_outsub" "$_p_ldef" "$_p_fmt" "$_p_load"
done < "$ROOT/$CONFIG_DIR/link/programs.tsv"
[ "$VERIFIED" -gt 0 ] || { echo "error: no matching program selected ($WANT_BUILDS)" >&2; exit 1; }
echo "Verified $VERIFIED executable(s) cleanly."
find_pslz_donor() {
    _want_stub="$1"
    if [ -n "${PSLZ_DONOR:-}" ]; then
        if [ -f "$PSLZ_DONOR" ]; then
            _dsha=$("$BUILD_TOOL" pslz-stub-sha256 "$(tool_path "$PSLZ_DONOR")" 2>/dev/null || true)
            [ "$_dsha" = "$_want_stub" ] && { printf '%s\n' "$PSLZ_DONOR"; return 0; }
            echo "error: PSLZ_DONOR ($PSLZ_DONOR) does not carry expected stub sha256 $_want_stub" >&2; exit 1
        elif [ -d "$PSLZ_DONOR" ]; then
            find "$PSLZ_DONOR" -type f 2>/dev/null > "$BUILD_DIR/tmp/find_donor.list" || true
            while IFS= read -r _dc; do
                [ -n "$_dc" ] || continue
                _dsha=$("$BUILD_TOOL" pslz-stub-sha256 "$(tool_path "$_dc")" 2>/dev/null || true)
                [ "$_dsha" = "$_want_stub" ] && { printf '%s\n' "$_dc"; return 0; }
            done < "$BUILD_DIR/tmp/find_donor.list"
            echo "error: no valid PSLZ donor with stub sha256 $_want_stub found in PSLZ_DONOR ($PSLZ_DONOR)" >&2; exit 1
        else
            echo "error: PSLZ_DONOR not found: $PSLZ_DONOR" >&2; exit 1
        fi
    fi
    if [ -n "${ORIG_DIR:-}" ] && [ -d "$ORIG_DIR" ]; then
        find "$ORIG_DIR" -type f 2>/dev/null > "$BUILD_DIR/tmp/find_donor.list" || true
        while IFS= read -r _dc; do
            [ -n "$_dc" ] || continue
            _dsha=$("$BUILD_TOOL" pslz-stub-sha256 "$(tool_path "$_dc")" 2>/dev/null || true)
            [ "$_dsha" = "$_want_stub" ] && { printf '%s\n' "$_dc"; return 0; }
        done < "$BUILD_DIR/tmp/find_donor.list"
    fi
    return 1
}
CONTAINERS_VERIFIED=0; PSLZ_PACK_SKIPPED=0; _cached_stub_sha=""; _cached_donor=""
while IFS="$TAB" read -r _c_name _c_build _c_fmt _c_outsub _c_members _c_sha; do
    case "$_c_name" in ''|'#'*|container) continue ;; esac
    _c_sha="${_c_sha%"$CR"}"
    [ "$_c_outsub" = "-" ] && _c_outsub=""
    _cout="$BUILD_DIR/out/${_c_outsub:+${_c_outsub}/}$_c_name"
    _ctmp="$BUILD_DIR/tmp/container_${CONTAINERS_VERIFIED}.bin"
    if [ "$_c_fmt" = "gzip-table" ]; then
        _c_slots=0; _c_missing=0; _c_present=0
        set --
        _old_ifs="$IFS"; IFS=,
        for _item in $_c_members; do
            IFS="$_old_ifs"
            _mp="${_item%@*}"; _mmt="${_item#*@}"
            _mpath=$(awk -F '\t' -v p="$_mp" '$1==p { print $2; exit }' "$BUILD_DIR/tmp/built_progs.tsv")
            if [ -n "$_mpath" ] && [ -f "$_mpath" ]; then
                set -- "$@" "$(tool_path "$_mpath")" "$_mmt"
                _c_present=$((_c_present + 1))
            else
                _c_missing=1
            fi
            _c_slots=$((_c_slots + 1))
        done
        IFS="$_old_ifs"
        if [ "$_c_missing" = "1" ]; then
            [ "$_c_present" -gt 0 ] && echo "  container ${_c_build}/${_c_name}: skipped (not all member overlays were selected in this run)"
            continue
        fi
        "$BUILD_TOOL" pack-gzip-container "$(tool_path "$_ctmp")" "$_c_slots" "$@"
        _gotsha=$(file_sha256 "$_ctmp")
        [ "$_gotsha" = "$_c_sha" ] || { echo "error: container ${_c_build}/${_c_name} sha256 mismatch: got $_gotsha, expected $_c_sha" >&2; exit 1; }
        mkdir -p "$(dirname "$_cout")"; mv "$_ctmp" "$_cout"
        echo "  container ${_c_build}/${_c_name}: $_gotsha OK ($_c_slots streams)"
        CONTAINERS_VERIFIED=$((CONTAINERS_VERIFIED + 1))
    elif [ "$_c_fmt" = "pslz" ]; then
        _mp="${_c_members%@*}"; _mstub="${_c_members#*@}"
        _mpath=$(awk -F '\t' -v p="$_mp" '$1==p { print $2; exit }' "$BUILD_DIR/tmp/built_progs.tsv")
        [ -n "$_mpath" ] && [ -f "$_mpath" ] || continue
        if [ "$_cached_stub_sha" != "$_mstub" ]; then
            _cached_stub_sha="$_mstub"
            _cached_donor=$(find_pslz_donor "$_mstub" || true)
        fi
        if [ -z "$_cached_donor" ]; then
            PSLZ_PACK_SKIPPED=$((PSLZ_PACK_SKIPPED + 1))
            continue
        fi
        "$BUILD_TOOL" pslz-pack "$(tool_path "$_mpath")" "$(tool_path "$_cached_donor")" "$(tool_path "$_ctmp")" "$_mstub"
        _gotsha=$(file_sha256 "$_ctmp")
        [ "$_gotsha" = "$_c_sha" ] || { echo "error: packed ${_c_build}/${_c_name} sha256 mismatch: got $_gotsha, expected $_c_sha" >&2; exit 1; }
        mkdir -p "$(dirname "$_cout")"; mv "$_ctmp" "$_cout"
        echo "  packed ${_c_build}/${_c_name}: $_gotsha OK (PSLZ retail disc EXE)"
        CONTAINERS_VERIFIED=$((CONTAINERS_VERIFIED + 1))
    else
        echo "error: unknown container format $_c_fmt in $CONFIG_DIR/containers.tsv" >&2; exit 1
    fi
done < "$ROOT/$CONFIG_DIR/containers.tsv"
if [ "$CONTAINERS_VERIFIED" -gt 0 ]; then echo "Verified $CONTAINERS_VERIFIED packed container(s) cleanly."; fi
if [ "$PSLZ_PACK_SKIPPED" -gt 0 ]; then echo "Note: set PSLZ_DONOR (or ORIG_DIR) to any retail disc PSLZ executable to also pack and verify $PSLZ_PACK_SKIPPED retail PSLZ disc executable(s)."; fi

if [ -n "$REPORT_DIR" ]; then
    if [ "$VERIFIED" -eq 15 ]; then
        for _repstem in 'SCPS_100.45' 'SCUS_941.94' 'SCES_009.84'; do
            _rep="$CONFIG_DIR/reports/${_repstem}.json"
            if [ -f "$_rep" ]; then
                mkdir -p "$REPORT_DIR"
                cp "$_rep" "$REPORT_DIR/${_repstem}.json"
                echo "  committed report: $REPORT_DIR/${_repstem}.json"
            fi
        done
    else
        echo "  committed reports not copied: only $VERIFIED of 15 executables verified"
    fi
fi
