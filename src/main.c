#include <windows.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <wchar.h>
#include <stdio.h>

/* TCC math.h workaround: provide needed math decls without including tcc math.h */
#include <stdlib.h>
double sqrt(double); double fabs(double); double sin(double); double cos(double);
double acos(double); double tan(double); double atan2(double,double); double fmod(double,double);
double floor(double); double ceil(double); double pow(double,double);
#define sqrtf(x) ((float)sqrt((double)(x)))
#define fabsf(x) ((float)fabs((double)(x)))
#define sinf(x) ((float)sin((double)(x)))
#define cosf(x) ((float)cos((double)(x)))
#define acosf(x) ((float)acos((double)(x)))
#define tanf(x) ((float)tan((double)(x)))
#define atan2f(a,b) ((float)atan2((double)(a),(double)(b)))
#define fmodf(a,b) ((float)fmod((double)(a),(double)(b)))
#define floorf(x) ((float)floor((double)(x)))
#define ceilf(x) ((float)ceil((double)(x)))
#define powf(a,b) ((float)pow((double)(a),(double)(b)))
#define roundf(x) ((float)floor((double)(x)+0.5))
static inline int _v0id_isnan(double x){ return x!=x; }
#ifdef isnan
#undef isnan
#endif
#define isnan(x) _v0id_isnan((double)(x))
#ifndef strtoll
#define strtoll _strtoi64
#endif
/* TCC's bundled Windows headers omit a few declarations we rely on. */
int WINAPI MultiByteToWideChar(UINT CodePage, DWORD dwFlags, LPCSTR lpMultiByteStr,
                               int cbMultiByte, LPWSTR lpWideCharStr, int cchWideChar);
int WINAPI WideCharToMultiByte(UINT CodePage, DWORD dwFlags, LPCWSTR lpWideCharStr,
                               int cchWideChar, LPSTR lpMultiByteStr, int cbMultiByte,
                               LPCSTR lpDefaultChar, LPBOOL lpUsedDefaultChar);
HINSTANCE WINAPI ShellExecuteW(HWND hwnd, LPCWSTR lpOperation, LPCWSTR lpFile,
                               LPCWSTR lpParameters, LPCWSTR lpDirectory, INT nShowCmd);

#define NANOSVG_SKIP_MATH_H
#define NANOSVG_IMPLEMENTATION
#include "../third_party/nanosvg.h"
#define NANOSVGRAST_IMPLEMENTATION
#include "../third_party/nanosvgrast.h"

#ifndef CP_UTF8
#define CP_UTF8 65001
#endif

#ifndef NIF_MESSAGE
#define NIF_MESSAGE 0x00000001
#endif
#ifndef NIF_ICON
#define NIF_ICON 0x00000002
#endif
#ifndef NIF_TIP
#define NIF_TIP 0x00000004
#endif
#ifndef NIM_ADD
#define NIM_ADD 0x00000000
#endif
#ifndef NIM_DELETE
#define NIM_DELETE 0x00000002
#endif
#ifndef WM_APP
#define WM_APP 0x8000
#endif
#ifndef WS_EX_TOOLWINDOW
#define WS_EX_TOOLWINDOW 0x00000080L
#endif
#ifndef WS_EX_LAYERED
#define WS_EX_LAYERED 0x00080000L
#endif
#ifndef WS_EX_TOPMOST
#define WS_EX_TOPMOST 0x00000008L
#endif
#ifndef ULW_ALPHA
#define ULW_ALPHA 0x00000002
#endif
#ifndef CF_UNICODETEXT
#define CF_UNICODETEXT 13
#endif
#define APP_CLASS L"V0idrunNative"
#define HOTKEY_ID 1
#define TIMER_ANIM  2
#define TIMER_OUTSIDE 3
#define TIMER_SEARCH 8
#define TIMER_LIST 7
#define TIMER_REMOVE 9
#define TIMER_RENDER 10
#define TIMER_CARET 11
#define TIMER_PANEL 12
#define TIMER_RAM 13
#define TIMER_WATCH 14
#define TRAY_ID 100
#define WM_TRAY (WM_APP + 1)
#define WM_SEARCH_DONE (WM_APP + 2)
#define WM_FALLBACK_DONE (WM_APP + 3)
#define WM_ICON_READY (WM_APP + 4)
#define WM_SHOW_INSTANCE (WM_APP + 5) /* sent by a second launch to show this instance */
static bool g_render_pending = false;
static void request_render(HWND hwnd) { g_render_pending = true; if (hwnd) SetTimer(hwnd, TIMER_RENDER, 16, NULL); }
#define ID_TRAY_SHOW 2001
#define ID_TRAY_EXIT 2002
#define ID_TRAY_SETTINGS 2003
#define ID_TRAY_REFRESH 2004
#define ID_CTX_RUN_ADMIN 3012
#define ID_CTX_CUT 3001
#define ID_CTX_COPY 3002
#define ID_CTX_PASTE 3003
#define ID_CTX_SELECTALL 3004
#define ID_CTX_UNDO 3005
#define ID_CTX_REDO 3006

#ifndef MAKEINTRESOURCEW
#define MAKEINTRESOURCEW(i) ((LPWSTR)((ULONG_PTR)((WORD)(i))))
#endif

typedef struct _NOTIFYICONDATAW_V0 {
    DWORD cbSize; HWND hWnd; UINT uID; UINT uFlags; UINT uCallbackMessage; HICON hIcon;
    WCHAR szTip[128];
} NOTIFYICONDATAW_V0;
typedef NOTIFYICONDATAW_V0 NOTIFYICONDATAW;
BOOL WINAPI Shell_NotifyIconW(DWORD dwMessage, NOTIFYICONDATAW *lpData);

typedef BOOL (WINAPI *PFN_UpdateLayeredWindow)(HWND,HDC,POINT*,SIZE*,HDC,POINT*,COLORREF,BLENDFUNCTION*,DWORD);
static PFN_UpdateLayeredWindow pUpdateLayeredWindow = NULL;
typedef BOOL (WINAPI *PFN_SPDAC)(void*);
typedef BOOL (WINAPI *PFN_SPDA)(void);
typedef UINT (WINAPI *PFN_GDFD)(void);

static HWND g_hwnd = NULL;
static HICON g_icon = NULL;
static HICON g_icon_large = NULL;
static HICON g_icon_small = NULL;
static NOTIFYICONDATAW g_nid;
static bool g_visible = false;
static bool g_animating = false;
static int g_anim_dir = 0; /* 1 show, -1 hide */
static int g_anim_step = 0;
static int g_anim_steps = 12;
static int g_base_x = 0;
static int g_base_y = 120;
static int g_win_w = 760;
static int g_win_h = 86;
static int g_slim_h = 56;
static int g_tall_h = 360;
static int g_cur_alpha = 0;
static int g_cur_yoff = -10;
static int g_dpi = 96;

/* input state */
static WCHAR g_input[1024];
static int g_input_len = 0;
static int g_caret = 0;
static int g_sel_anchor = -1; /* -1 = no selection */
static bool g_settings_open = false;
static int g_scroll_x = 0;
static bool g_input_focused = true;
static bool g_caret_on = true;
static bool g_mouse_selecting = false;
static DWORD g_last_click_ms = 0;
static int g_click_count = 0;
static int g_last_click_x = 0;
static int g_last_click_y = 0;

static bool g_panel_animating = false;
static int g_panel_dir = 0;
static int g_toggle_anim[11] = {100,0,100,100,0,0,100,100,100,0,0}; /* show_recents,startup,animations,pins,private,fuzzy,calc,calc_deg,conversions,currency_online,folder_sizes */
static int g_perf_anim[8] = {0,0,0,0,0,0,0,0}; /* optimize master + 7 options */
static int g_ui_hover = -1; /* 1 = reset btn */
static bool g_slider_dragging = false;
static bool g_slider_dragging_opacity = false;
static DWORD g_ram_used_mb = 0;
static DWORD g_ram_total_mb = 0;
static RECT g_link_rect = {0,0,0,0};
static bool g_link_hover = false;
static int g_settings_tab = 0; /* 0=General 1=Appearance */
static bool g_private_query = false; /* current query has /p */
static bool g_modal_block = false; /* prevent hide while modal dialog open */
static bool g_hotkey_capture = false;
static bool g_file_watch_dirty = false;
static DWORD g_file_watch_last = 0;

#define MAX_CLIPS 20
static WCHAR g_clips[MAX_CLIPS][512];
static int g_clip_count = 0;
static bool g_ignore_clipboard = false;

static void clip_push_text(const WCHAR *txt) {
    if (!txt || !txt[0]) return;
    WCHAR tmp[512]; lstrcpynW(tmp, txt, 512);
    while(tmp[0]==L' '||tmp[0]==L'\t'||tmp[0]==L'\r'||tmp[0]==L'\n') memmove(tmp,tmp+1,sizeof(WCHAR)*(lstrlenW(tmp)));
    int len=lstrlenW(tmp); while(len>0 && (tmp[len-1]==L' '||tmp[len-1]==L'\t'||tmp[len-1]==L'\r'||tmp[len-1]==L'\n')) tmp[--len]=0;
    if (!tmp[0]) return;
    int found=-1; for(int i=0;i<g_clip_count;i++){ if(lstrcmpW(g_clips[i],tmp)==0){found=i;break;} }
    if (found>=0) { for(int i=found;i>0;i--) lstrcpynW(g_clips[i],g_clips[i-1],512); lstrcpynW(g_clips[0],tmp,512); return; }
    if (g_clip_count < MAX_CLIPS) g_clip_count++;
    for(int i=g_clip_count-1;i>0;i--) lstrcpynW(g_clips[i],g_clips[i-1],512);
    lstrcpynW(g_clips[0],tmp,512);
}
static void clip_capture(void) {
    if (!IsClipboardFormatAvailable(CF_UNICODETEXT)) return;
    if (!OpenClipboard(g_hwnd)) return;
    HANDLE h = GetClipboardData(CF_UNICODETEXT);
    if (h) {
        WCHAR *p = (WCHAR*)GlobalLock(h);
        if (p) { clip_push_text(p); GlobalUnlock(h); }
    }
    CloseClipboard();
}
static void start_clipboard_listener(HWND hwnd) {
    typedef BOOL (WINAPI *PFN_AddClipboardFormatListener)(HWND);
    HMODULE u = GetModuleHandleW(L"user32.dll");
    if (u) { PFN_AddClipboardFormatListener p = (PFN_AddClipboardFormatListener)GetProcAddress(u, "AddClipboardFormatListener"); if (p) p(hwnd); }
}
static void stop_clipboard_listener(HWND hwnd) {
    typedef BOOL (WINAPI *PFN_RemoveClipboardFormatListener)(HWND);
    HMODULE u = GetModuleHandleW(L"user32.dll");
    if (u) { PFN_RemoveClipboardFormatListener p = (PFN_RemoveClipboardFormatListener)GetProcAddress(u, "RemoveClipboardFormatListener"); if (p) p(hwnd); }
}


typedef struct { DWORD cb; DWORD PageFaultCount; SIZE_T PeakWorkingSetSize; SIZE_T WorkingSetSize; SIZE_T QuotaPeakPagedPoolUsage; SIZE_T QuotaPagedPoolUsage; SIZE_T QuotaPeakNonPagedPoolUsage; SIZE_T QuotaNonPagedPoolUsage; SIZE_T PagefileUsage; SIZE_T PeakPagefileUsage; } MY_PROCESS_MEMORY_COUNTERS;
typedef BOOL (WINAPI *PFN_GetProcessMemoryInfo)(HANDLE, MY_PROCESS_MEMORY_COUNTERS*, DWORD);
static void update_ram_usage(void) {
    HMODULE ps = LoadLibraryW(L"psapi.dll");
    PFN_GetProcessMemoryInfo pfn = ps ? (PFN_GetProcessMemoryInfo)GetProcAddress(ps, "GetProcessMemoryInfo") : NULL;
    if (!pfn) {
        HMODULE k32 = GetModuleHandleW(L"kernel32.dll");
        if (k32) pfn = (PFN_GetProcessMemoryInfo)GetProcAddress(k32, "K32GetProcessMemoryInfo");
    }
    if (pfn) {
        MY_PROCESS_MEMORY_COUNTERS mc; ZeroMemory(&mc, sizeof(mc)); mc.cb = sizeof(mc);
        if (pfn(GetCurrentProcess(), &mc, sizeof(mc))) {
            g_ram_used_mb = (DWORD)(mc.WorkingSetSize / (1024ULL*1024ULL));
            g_ram_total_mb = 0; /* app-only */
        }
    }
}

typedef struct { WCHAR text[1024]; int len; int caret; } UndoState;
static UndoState g_undo[128];
static int g_undo_n = 0;
static UndoState g_redo[128];
static int g_redo_n = 0;

static void clear_sel(void);
static void push_undo(void) {
    if (g_undo_n < 128) {
        memcpy(g_undo[g_undo_n].text, g_input, sizeof(WCHAR)*(g_input_len+1));
        g_undo[g_undo_n].len = g_input_len;
        g_undo[g_undo_n].caret = g_caret;
        g_undo_n++;
    } else {
        memmove(&g_undo[0], &g_undo[1], sizeof(UndoState)*127);
        memcpy(g_undo[127].text, g_input, sizeof(WCHAR)*(g_input_len+1));
        g_undo[127].len = g_input_len;
        g_undo[127].caret = g_caret;
    }
    g_redo_n = 0;
}
static void do_undo(void) {
    if (g_undo_n <= 0) return;
    /* push current to redo */
    if (g_redo_n < 128) { memcpy(g_redo[g_redo_n].text,g_input,sizeof(WCHAR)*(g_input_len+1)); g_redo[g_redo_n].len=g_input_len; g_redo[g_redo_n].caret=g_caret; g_redo_n++; }
    g_undo_n--;
    memcpy(g_input, g_undo[g_undo_n].text, sizeof(WCHAR)*(g_undo[g_undo_n].len+1));
    g_input_len = g_undo[g_undo_n].len; g_caret = g_undo[g_undo_n].caret; clear_sel();
}
static void do_redo(void) {
    if (g_redo_n <= 0) return;
    if (g_undo_n < 128) { memcpy(g_undo[g_undo_n].text,g_input,sizeof(WCHAR)*(g_input_len+1)); g_undo[g_undo_n].len=g_input_len; g_undo[g_undo_n].caret=g_caret; g_undo_n++; }
    g_redo_n--;
    memcpy(g_input, g_redo[g_redo_n].text, sizeof(WCHAR)*(g_redo[g_redo_n].len+1));
    g_input_len = g_redo[g_redo_n].len; g_caret = g_redo[g_redo_n].caret; clear_sel();
}

/* ---- config ---- */
typedef struct {
    bool show_recents;
    bool run_at_startup;
    bool animations_enabled;
    bool show_pins;
    int ui_scale; /* percent */
    bool private_mode;
    int accent_r;
    int accent_g;
    int accent_b;
    int search_provider; /* 0=google 1=ddg 2=bing 3=brave */
    UINT hotkey_mod;
    UINT hotkey_vk;
    int window_alpha; /* 40..100 */
    bool calc_enabled;
    bool calc_degrees;
    bool conversions_enabled;
    bool fuzzy_search;
    bool currency_online; /* false=offline static rates, true=fetch live rates */
    bool folder_sizes; /* compute recursive folder sizes (off by default: can be slow) */
    bool optimize;     /* master performance switch */
    bool opt_render_buf;
    bool opt_gdi_cache;
    bool opt_icon_io;
    bool opt_caret;
    bool opt_static_mem;
    bool opt_worker;
    bool opt_buckets;
} Config;
static Config g_cfg = { true, false, true, true, 100, false, 86, 156, 255, 0, MOD_ALT, VK_SPACE, 96, true, true, true, false, false, false,
                        false, false, false, false, false, false, false, false };

typedef struct { const char *name; double usdPerUnit; const WCHAR *label; } CurRate;
static CurRate g_cur_rates[] = {
    {"usd",1.0,L"USD"}, {"eur",1.08,L"EUR"}, {"gbp",1.27,L"GBP"},
    {"pen",0.292,L"PEN"}, {"mad",0.100,L"MAD"}, {"jpy",0.0064,L"JPY"},
    {"cad",0.73,L"CAD"}, {"aud",0.65,L"AUD"}, {"chf",1.11,L"CHF"}
};
static const int g_cur_rates_count = 9;
static volatile LONG g_cur_fetching = 0;
static DWORD g_cur_last_fetch = 0;

typedef struct {
    WCHAR name[128];
    WCHAR keyword[64];
    WCHAR command[1024];
    WCHAR desc[128];
} Plugin;
static Plugin g_plugins[64];
static int g_plugin_count = 0;

static void get_cdir_slash(WCHAR *out, int cap) {
    GetCurrentDirectoryW(cap, out);
    for (int i=0; out[i]; i++) if (out[i] == L'\\') out[i] = L'/';
}

static void expand_plugin_vars(const WCHAR *in, WCHAR *out, int cap) {
    WCHAR cdir[MAX_PATH]; get_cdir_slash(cdir, MAX_PATH);
    int j=0;
    for (int i=0; in[i] && j < cap-1; ) {
        if (in[i]==L'$' && in[i+1]==L'{' && wcsncmp(in+i, L"${cdir}", 7)==0) {
            for (int k=0; cdir[k] && j < cap-1; k++) out[j++]=cdir[k];
            i += 7;
        } else {
            out[j++] = in[i++];
        }
    }
    out[j]=0;
}

static void json_extract_string(const char *obj, const char *key, WCHAR *out, int cap) {
    out[0]=0;
    char pat[64]; wsprintfA(pat, "\"%s\"", key);
    const char *p = strstr(obj, pat);
    if (!p) return;
    p = strchr(p, ':'); if (!p) return; p++;
    while (*p==' '||*p=='\t'||*p=='\r'||*p=='\n') p++;
    if (*p != '"') return;
    p++;
    char tmp[1024]; int n=0;
    while (*p && *p != '"' && n < (int)sizeof(tmp)-1) {
        if (*p == '\\' && p[1]) { p++; tmp[n++] = *p++; continue; }
        tmp[n++] = *p++;
    }
    tmp[n]=0;
    MultiByteToWideChar(CP_UTF8, 0, tmp, -1, out, cap);
}
static void load_plugins(void) {
    g_plugin_count = 0;
    WCHAR path[MAX_PATH]; GetModuleFileNameW(NULL, path, MAX_PATH);
    WCHAR *sl = wcsrchr(path, L'\\'); if (sl) *sl = 0; else path[0]=0;
    lstrcatW(path, L"\\plugins.json");
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) {
        GetModuleFileNameW(NULL, path, MAX_PATH);
        sl = wcsrchr(path, L'\\'); if (sl) *sl = 0; else path[0]=0;
        lstrcatW(path, L"\\plugins\\plugins.json");
        f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    }
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD sz = GetFileSize(f, NULL);
    if (sz == INVALID_FILE_SIZE || sz == 0 || sz > 1024*1024) { CloseHandle(f); return; }
    char *buf = (char*)malloc(sz+1);
    if (!buf) { CloseHandle(f); return; }
    DWORD rd=0; ReadFile(f, buf, sz, &rd, NULL); CloseHandle(f);
    buf[rd]=0;
    const char *p = buf;
    while (*p && g_plugin_count < 64) {
        const char *obj = strchr(p, '{');
        if (!obj) break;
        const char *end = strchr(obj, '}');
        if (!end) break;
        int len = (int)(end - obj + 1);
        char tmp[4096]; if (len > 4095) len = 4095;
        memcpy(tmp, obj, len); tmp[len]=0;
        Plugin pl; ZeroMemory(&pl, sizeof(pl));
        json_extract_string(tmp, "name", pl.name, 128);
        json_extract_string(tmp, "keyword", pl.keyword, 64);
        json_extract_string(tmp, "command", pl.command, 1024);
        json_extract_string(tmp, "desc", pl.desc, 128);
        if (pl.name[0] && pl.command[0]) {
            if (!pl.keyword[0]) lstrcpynW(pl.keyword, pl.name, 64);
            if (!pl.desc[0]) lstrcpynW(pl.desc, L"Plugin command", 128);
            g_plugins[g_plugin_count++] = pl;
        }
        p = end + 1;
    }
    free(buf);
}
static void run_plugin_command(HWND hwnd, const Plugin *pl) {
    if (!pl || !pl->command[0]) return;
    WCHAR cmd[1200]; expand_plugin_vars(pl->command, cmd, 1200);
    /* execute via cmd /C so quotes/paths work */
    WCHAR args[1400]; wsprintfW(args, L"/C %s", cmd);
    ShellExecuteW(hwnd ? hwnd : g_hwnd, L"open", L"cmd.exe", args, NULL, SW_HIDE);
}

static double json_find_number(const char *json, const char *key) {
    if (!json || !key) return 0.0;
    char pat[64];
    wsprintfA(pat, "\"%s\"", key);
    const char *p = strstr(json, pat);
    if (!p) return 0.0;
    p = strchr(p, ':');
    if (!p) return 0.0;
    p++;
    while (*p==' '||*p=='\t'||*p=='\r'||*p=='\n') p++;
    return strtod(p, NULL);
}

static void apply_online_rates_json(const char *json) {
    /* API returns rates as USD -> X (units per USD). We store usdPerUnit = 1 / rate */
    double pen = json_find_number(json, "PEN");
    double mad = json_find_number(json, "MAD");
    double eur = json_find_number(json, "EUR");
    double gbp = json_find_number(json, "GBP");
    double jpy = json_find_number(json, "JPY");
    double cad = json_find_number(json, "CAD");
    double aud = json_find_number(json, "AUD");
    double chf = json_find_number(json, "CHF");
    if (eur > 0) g_cur_rates[1].usdPerUnit = 1.0/eur;
    if (gbp > 0) g_cur_rates[2].usdPerUnit = 1.0/gbp;
    if (pen > 0) g_cur_rates[3].usdPerUnit = 1.0/pen;
    if (mad > 0) g_cur_rates[4].usdPerUnit = 1.0/mad;
    if (jpy > 0) g_cur_rates[5].usdPerUnit = 1.0/jpy;
    if (cad > 0) g_cur_rates[6].usdPerUnit = 1.0/cad;
    if (aud > 0) g_cur_rates[7].usdPerUnit = 1.0/aud;
    if (chf > 0) g_cur_rates[8].usdPerUnit = 1.0/chf;
    g_cur_last_fetch = GetTickCount();
}

static DWORD WINAPI currency_fetch_thread(LPVOID p) {
    (void)p;
    /* Use WinHTTP */
    HMODULE wh = LoadLibraryW(L"winhttp.dll");
    if (!wh) { InterlockedExchange(&g_cur_fetching, 0); return 0; }
    typedef LPVOID HINTERNET;
    typedef HINTERNET (WINAPI *PFN_WinHttpOpen)(LPCWSTR,DWORD,LPCWSTR,LPCWSTR,DWORD);
    typedef HINTERNET (WINAPI *PFN_WinHttpConnect)(HINTERNET,LPCWSTR,WORD,DWORD);
    typedef HINTERNET (WINAPI *PFN_WinHttpOpenRequest)(HINTERNET,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR*,DWORD);
    typedef BOOL (WINAPI *PFN_WinHttpSendRequest)(HINTERNET,LPCWSTR,DWORD,LPVOID,DWORD,DWORD,DWORD_PTR);
    typedef BOOL (WINAPI *PFN_WinHttpReceiveResponse)(HINTERNET,LPVOID);
    typedef BOOL (WINAPI *PFN_WinHttpReadData)(HINTERNET,LPVOID,DWORD,LPDWORD);
    typedef BOOL (WINAPI *PFN_WinHttpCloseHandle)(HINTERNET);
    PFN_WinHttpOpen pOpen = (PFN_WinHttpOpen)GetProcAddress(wh, "WinHttpOpen");
    PFN_WinHttpConnect pConnect = (PFN_WinHttpConnect)GetProcAddress(wh, "WinHttpConnect");
    PFN_WinHttpOpenRequest pReq = (PFN_WinHttpOpenRequest)GetProcAddress(wh, "WinHttpOpenRequest");
    PFN_WinHttpSendRequest pSend = (PFN_WinHttpSendRequest)GetProcAddress(wh, "WinHttpSendRequest");
    PFN_WinHttpReceiveResponse pRecv = (PFN_WinHttpReceiveResponse)GetProcAddress(wh, "WinHttpReceiveResponse");
    PFN_WinHttpReadData pRead = (PFN_WinHttpReadData)GetProcAddress(wh, "WinHttpReadData");
    PFN_WinHttpCloseHandle pClose = (PFN_WinHttpCloseHandle)GetProcAddress(wh, "WinHttpCloseHandle");
    if (!pOpen||!pConnect||!pReq||!pSend||!pRecv||!pRead||!pClose) { FreeLibrary(wh); InterlockedExchange(&g_cur_fetching,0); return 0; }
    HINTERNET s = pOpen(L"v0idrun/1.0", 0/*WINHTTP_ACCESS_TYPE_DEFAULT_PROXY*/, NULL, NULL, 0);
    HINTERNET c = s ? pConnect(s, L"open.er-api.com", 443, 0) : NULL;
    HINTERNET r = c ? pReq(c, L"GET", L"/v6/latest/USD", NULL, NULL, NULL, 0x00800000 /*WINHTTP_FLAG_SECURE*/) : NULL;
    BOOL ok = FALSE;
    char *buf = NULL; int cap = 0; int len = 0;
    if (r) ok = pSend(r, NULL, 0, NULL, 0, 0, 0);
    if (ok) ok = pRecv(r, NULL);
    if (ok) {
        cap = 65536; buf = (char*)malloc(cap); len = 0;
        if (buf) {
            for (;;) {
                DWORD got = 0; if (!pRead(r, buf+len, (DWORD)(cap-1-len), &got) || got==0) break;
                len += (int)got; if (len >= cap-1) break;
            }
            buf[len] = 0;
        }
    }
    if (buf && len > 0) apply_online_rates_json(buf);
    if (buf) free(buf);
    if (r) pClose(r); if (c) pClose(c); if (s) pClose(s);
    FreeLibrary(wh);
    InterlockedExchange(&g_cur_fetching, 0);
    return 0;
}

static void trigger_currency_fetch(void) {
    /* throttle: 10 min */
    DWORD now = GetTickCount();
    if (g_cur_last_fetch && (now - g_cur_last_fetch) < 10*60*1000) return;
    if (InterlockedCompareExchange(&g_cur_fetching, 1, 0) != 0) return;
    HANDLE th = CreateThread(NULL, 0, currency_fetch_thread, NULL, 0, NULL);
    if (th) CloseHandle(th); else InterlockedExchange(&g_cur_fetching, 0);
}

#define MAX_RESULTS 40
#define MAX_INDEX 4000
#define MAX_RECENTS 20

typedef struct {
    WCHAR name[MAX_PATH];
    WCHAR name_lc[MAX_PATH];
    WCHAR path[MAX_PATH];
    WCHAR kind[16]; /* app/file/folder/drive/cmd/web/setting/filter */
    WCHAR desc[128];
    int score;
    bool pinned;
    int enter_anim; /* 0..100, 100=settled */
    int remove_anim; /* 0..100 */
    bool removing;
    int launch_count;
} Result;

static Result g_results[MAX_RESULTS];
static int g_results_count = 0;
static int g_selected = 0;
static int g_scroll_row = 0; /* first visible row */
static float g_scroll_anim = 0.0f; /* animated row offset */
static float g_scroll_target = 0.0f; /* smooth scroll target */
static RECT g_scrollbar_track = {0,0,0,0};
static RECT g_scrollbar_thumb = {0,0,0,0};
static bool g_scrollbar_visible = false;
static bool g_scrollbar_drag = false;
static int g_scrollbar_drag_y = 0;
static float g_scrollbar_drag_start_anim = 0.0f;
static int g_list_anim = 0; /* 0..100 */
static Result *g_index_a = NULL;
static Result *g_index_b = NULL;
static Result *g_index = NULL;
static int g_index_cap = 0;
static void index_storage_init(void) {
    if (g_index_a) return;
    g_index_cap = (g_cfg.optimize && g_cfg.opt_static_mem) ? 256 : MAX_INDEX;
    g_index_a = (Result*)HeapAlloc(GetProcessHeap(), 0, sizeof(Result) * g_index_cap);
    g_index_b = (Result*)HeapAlloc(GetProcessHeap(), 0, sizeof(Result) * g_index_cap);
    g_index = g_index_a;
}
static bool index_storage_grow(void);

static int g_index_count = 0;
static bool g_index_ready = false;
static volatile LONG g_indexing = 0;
static DWORD g_last_index_ms = 0;
static CRITICAL_SECTION g_index_cs;
static bool g_index_cs_init = false;
/* split index ranges (within active buffer, after partition) */
static int g_idx_apps_off=0,g_idx_apps_cnt=0;
static int g_idx_files_off=0,g_idx_files_cnt=0;
static int g_idx_folders_off=0,g_idx_folders_cnt=0;
static int g_idx_drives_off=0,g_idx_drives_cnt=0;
static int g_idx_other_off=0,g_idx_other_cnt=0;
/* index build target (used by index thread only) */
static Result *g_index_build = NULL;
static int g_index_build_count = 0;
static bool index_storage_grow(void) {
    if (!(g_cfg.optimize && g_cfg.opt_static_mem)) return false;
    if (g_index_cap >= MAX_INDEX) return false;
    int newcap = g_index_cap * 2; if (newcap > MAX_INDEX) newcap = MAX_INDEX;
    bool activeA = (g_index == g_index_a);
    Result *na = (Result*)HeapReAlloc(GetProcessHeap(), 0, g_index_a, sizeof(Result) * newcap);
    if (!na) return false;
    g_index_a = na;
    Result *nb = (Result*)HeapReAlloc(GetProcessHeap(), 0, g_index_b, sizeof(Result) * newcap);
    if (!nb) return false;
    g_index_b = nb;
    g_index = activeA ? g_index_a : g_index_b;
    g_index_build = activeA ? g_index_b : g_index_a;
    g_index_cap = newcap;
    return true;
}
static Result g_recents[MAX_RECENTS];
static int g_recents_count = 0;
static bool g_showing_recents = false;
static int g_hover_result = -1;
static int g_hover_close = -1; /* index in results where close hovered */
static int g_ctx_result = -1;
static bool g_ctx_from_recents = false;
static int g_remove_idx = -1;
static int g_remove_anim = 0; /* 0..100 */
static int g_remove_phase = 0; /* 1=slide/fade,2=gap close */

#define ID_CTX_OPEN_LOC 3007
#define ID_CTX_COPY_PATH 3008
#define ID_CTX_PIN 3009
#define ID_CTX_UNPIN 3010
#define ID_CTX_REMOVE_RECENT 3011


typedef struct { HICON hIcon; int iIcon; DWORD dwAttributes; WCHAR szDisplayName[MAX_PATH]; WCHAR szTypeName[80]; } MY_SHFILEINFOW;
#ifndef SHGFI_ICON
#define SHGFI_ICON 0x000000100
#endif
#ifndef SHGFI_SMALLICON
#define SHGFI_SMALLICON 0x000000001
#endif
#ifndef SHGFI_LARGEICON
#define SHGFI_LARGEICON 0x000000000
#endif
#ifndef SHGFI_USEFILEATTRIBUTES
#define SHGFI_USEFILEATTRIBUTES 0x000000010
#endif
#ifndef SHGFI_SYSICONINDEX
#define SHGFI_SYSICONINDEX 0x000004000
#endif
#ifndef SHIL_JUMBO
#define SHIL_JUMBO 0x4
#endif
#ifndef SHIL_EXTRALARGE
#define SHIL_EXTRALARGE 0x2
#endif
typedef DWORD_PTR (WINAPI *PFN_SHGetFileInfoW)(LPCWSTR,DWORD,MY_SHFILEINFOW*,UINT,UINT);
typedef HRESULT (WINAPI *PFN_SHGetImageList)(int, REFIID, void**);
typedef HRESULT (WINAPI *PFN_ImageList_GetIcon)(void*, int, UINT, HICON*);

static void str_lower_copy(WCHAR *dst, const WCHAR *src, int cap);
typedef UINT (WINAPI *PFN_ExtractIconExW)(LPCWSTR,int,HICON*,HICON*,UINT);
typedef UINT (WINAPI *PFN_PrivateExtractIconsW)(LPCWSTR,int,int,int,HICON*,UINT*,UINT,UINT);

#define ICON_CACHE_MAX 24
typedef struct { WCHAR path[MAX_PATH]; HICON icon; int size; DWORD tick; } IconCacheEntry;
static IconCacheEntry g_icon_cache[ICON_CACHE_MAX];
static int g_icon_cache_count = 0;

#define ICON_CANON 64
#define ICON_DISK_MAX 512
#define ICON_DISK_MAX_BYTES (8u*1024u*1024u)
typedef struct { unsigned long long hash; DWORD offset; DWORD len; int w; int h; DWORD last_used; } IconDiskIndex;
static IconDiskIndex g_icon_disk[ICON_DISK_MAX];
static int g_icon_disk_count = 0;
static bool g_icon_disk_loaded = false;
static HANDLE g_icon_pack = INVALID_HANDLE_VALUE;
static DWORD g_icon_use_seq = 1;


static unsigned long long hash_path_size(const WCHAR *pathW, int size) {
    unsigned long long h = 1469598103934665603ULL;
    for (int i=0; pathW[i]; i++) {
        WCHAR c = pathW[i];
        if (c >= 'A' && c <= 'Z') c = (WCHAR)(c - 'A' + 'a');
        unsigned char b1 = (unsigned char)(c & 0xFF);
        unsigned char b2 = (unsigned char)((c >> 8) & 0xFF);
        h ^= b1; h *= 1099511628211ULL;
        h ^= b2; h *= 1099511628211ULL;
    }
    h ^= (unsigned long long)(unsigned int)size;
    h *= 1099511628211ULL;
    return h;
}

static void get_exe_dir(WCHAR *out, DWORD cap);
static void get_index_cache_path(WCHAR *out, int cap) {
    out[0]=0; GetModuleFileNameW(NULL, out, cap);
    WCHAR *slash = wcsrchr(out, L'\\'); if (slash) slash[1]=0; else lstrcpynW(out, L".\\", cap);
    lstrcatW(out, L"cache\\index.dat");
}

static void index_cache_save(void) {
    if (g_index_count <= 0) return;
    WCHAR dir[MAX_PATH]; dir[0]=0; GetModuleFileNameW(NULL, dir, MAX_PATH);
    WCHAR *slash = wcsrchr(dir, L'\\'); if (slash) slash[1]=0;
    WCHAR cacheDir[MAX_PATH]; lstrcpynW(cacheDir, dir, MAX_PATH); lstrcatW(cacheDir, L"cache");
    CreateDirectoryW(cacheDir, NULL);
    WCHAR p[MAX_PATH]; get_index_cache_path(p, MAX_PATH);
    HANDLE f = CreateFileW(p, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD wr=0; DWORD magic = 0x58313056; /* V0IX */
    DWORD ver = 1; DWORD count = (DWORD)g_index_count;
    WriteFile(f,&magic,4,&wr,NULL); WriteFile(f,&ver,4,&wr,NULL); WriteFile(f,&count,4,&wr,NULL);
    for (int i=0;i<g_index_count;i++) {
        Result *r = &g_index[i];
        WriteFile(f, r->name, sizeof(r->name), &wr, NULL);
        WriteFile(f, r->path, sizeof(r->path), &wr, NULL);
        WriteFile(f, r->kind, sizeof(r->kind), &wr, NULL);
        WriteFile(f, &r->score, sizeof(r->score), &wr, NULL);
    }
    CloseHandle(f);
}

static void index_cache_load(void) {
    WCHAR p[MAX_PATH]; get_index_cache_path(p, MAX_PATH);
    HANDLE f = CreateFileW(p, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD rd=0, magic=0, ver=0, count=0;
    if (!ReadFile(f,&magic,4,&rd,NULL) || rd!=4 || magic!=0x58313056) { CloseHandle(f); return; }
    if (!ReadFile(f,&ver,4,&rd,NULL) || rd!=4 || ver!=1) { CloseHandle(f); return; }
    if (!ReadFile(f,&count,4,&rd,NULL) || rd!=4) { CloseHandle(f); return; }
    index_storage_init();
    if (count > MAX_INDEX) count = MAX_INDEX;
    while ((DWORD)g_index_cap < count && index_storage_grow()) { }
    if (count > (DWORD)g_index_cap) count = (DWORD)g_index_cap;
    for (DWORD i=0;i<count;i++) {
        Result tmp; ZeroMemory(&tmp,sizeof(tmp));
        if (!ReadFile(f,tmp.name,sizeof(tmp.name),&rd,NULL) || rd!=sizeof(tmp.name)) break;
        if (!ReadFile(f,tmp.path,sizeof(tmp.path),&rd,NULL) || rd!=sizeof(tmp.path)) break;
        if (!ReadFile(f,tmp.kind,sizeof(tmp.kind),&rd,NULL) || rd!=sizeof(tmp.kind)) break;
        if (!ReadFile(f,&tmp.score,sizeof(tmp.score),&rd,NULL) || rd!=sizeof(tmp.score)) break;
        /* rebuild name_lc */
        for(int j=0;j<MAX_PATH-1 && tmp.name[j];j++){ WCHAR c=tmp.name[j]; tmp.name_lc[j]=(c>='A'&&c<='Z')?(WCHAR)(c-'A'+'a'):c; }
        g_index[i]=tmp;
    }
    g_index_count = (int)count;
    CloseHandle(f);
    g_index_ready = (g_index_count > 0);
}

static void get_cache_file_path(WCHAR *out, int cap) {
    out[0]=0;
    get_exe_dir(out, cap);
    lstrcatW(out, L"\\cache");
    CreateDirectoryW(out, NULL);
    lstrcatW(out, L"\\icons.pack");
}

static void icon_pack_close(void) {
    if (g_icon_pack != INVALID_HANDLE_VALUE) { CloseHandle(g_icon_pack); g_icon_pack = INVALID_HANDLE_VALUE; }
}

static void icon_disk_ensure_loaded(void) {
    if (g_icon_disk_loaded) return;
    g_icon_disk_loaded = true;
    g_icon_disk_count = 0;
    WCHAR p[MAX_PATH]; get_cache_file_path(p, MAX_PATH);
    HANDLE f = CreateFileW(p, GENERIC_READ, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD sz = GetFileSize(f, NULL);
    if (sz == INVALID_FILE_SIZE || sz < 8) { CloseHandle(f); return; }
    DWORD rd=0; char magic[4];
    if (!ReadFile(f, magic, 4, &rd, NULL) || rd!=4) { CloseHandle(f); return; }
    if (!(magic[0]=='V'&&magic[1]=='I'&&magic[2]=='C'&&magic[3]=='3')) {
        /* legacy/unbounded pack (VIC1/VIC2): drop it and rebuild at canonical size */
        CloseHandle(f); DeleteFileW(p); return;
    }
    DWORD off = 4;
    while (off + 28 <= sz && g_icon_disk_count < ICON_DISK_MAX) {
        SetFilePointer(f, off, NULL, FILE_BEGIN);
        unsigned long long hashv=0; int canon=0,wv=0,hv=0; DWORD dataLen=0, used=0;
        if (!ReadFile(f, &hashv, 8, &rd, NULL) || rd!=8) break;
        if (!ReadFile(f, &canon, 4, &rd, NULL) || rd!=4) break;
        if (!ReadFile(f, &wv, 4, &rd, NULL) || rd!=4) break;
        if (!ReadFile(f, &hv, 4, &rd, NULL) || rd!=4) break;
        if (!ReadFile(f, &dataLen, 4, &rd, NULL) || rd!=4) break;
        if (!ReadFile(f, &used, 4, &rd, NULL) || rd!=4) break;
        if (wv<=0||hv<=0||wv>512||hv>512||dataLen==0||dataLen > (DWORD)(wv*hv*8+64)) break;
        if (off + 28 + dataLen > sz) break;
        g_icon_disk[g_icon_disk_count].hash = hashv;
        g_icon_disk[g_icon_disk_count].offset = off + 28;
        g_icon_disk[g_icon_disk_count].len = dataLen;
        g_icon_disk[g_icon_disk_count].w = wv;
        g_icon_disk[g_icon_disk_count].h = hv;
        g_icon_disk[g_icon_disk_count].last_used = used ? used : g_icon_use_seq++;
        if (used > g_icon_use_seq) g_icon_use_seq = used;
        g_icon_disk_count++;
        off += 28 + dataLen;
    }
    CloseHandle(f);
}

static HICON icon_from_bgra(const unsigned char *bgra, int w, int h) {
    if (!bgra || w<=0 || h<=0) return NULL;
    BITMAPV5HEADER bi; ZeroMemory(&bi,sizeof(bi));
    bi.bV5Size=sizeof(bi); bi.bV5Width=w; bi.bV5Height=-h; bi.bV5Planes=1; bi.bV5BitCount=32; bi.bV5Compression=BI_BITFIELDS;
    bi.bV5RedMask=0x00FF0000; bi.bV5GreenMask=0x0000FF00; bi.bV5BlueMask=0x000000FF; bi.bV5AlphaMask=0xFF000000;
    void *bitsv=NULL; HDC screen=GetDC(NULL);
    HBITMAP dib = CreateDIBSection(screen, (BITMAPINFO*)&bi, DIB_RGB_COLORS, &bitsv, NULL, 0);
    ReleaseDC(NULL, screen);
    if (!dib || !bitsv) { if(dib) DeleteObject(dib); return NULL; }
    memcpy(bitsv, bgra, (size_t)w*h*4);
    HBITMAP mask = CreateBitmap(w,h,1,1,NULL);
    ICONINFO ii; ZeroMemory(&ii,sizeof(ii)); ii.fIcon=TRUE; ii.hbmColor=dib; ii.hbmMask=mask;
    HICON icon = CreateIconIndirect(&ii);
    DeleteObject(mask);
    DeleteObject(dib);
    return icon;
}

static BOOL icon_to_bgra(HICON icon, int size, unsigned char *out, int outBytes) {
    if (!icon || !out || outBytes < size*size*4) return FALSE;
    BITMAPV5HEADER bi; ZeroMemory(&bi,sizeof(bi));
    bi.bV5Size=sizeof(bi); bi.bV5Width=size; bi.bV5Height=-size; bi.bV5Planes=1; bi.bV5BitCount=32; bi.bV5Compression=BI_BITFIELDS;
    bi.bV5RedMask=0x00FF0000; bi.bV5GreenMask=0x0000FF00; bi.bV5BlueMask=0x000000FF; bi.bV5AlphaMask=0xFF000000;
    void *bitsv=NULL; HDC screen=GetDC(NULL);
    HBITMAP dib = CreateDIBSection(screen, (BITMAPINFO*)&bi, DIB_RGB_COLORS, &bitsv, NULL, 0);
    if (!dib || !bitsv) { if(dib) DeleteObject(dib); ReleaseDC(NULL,screen); return FALSE; }
    HDC mem = CreateCompatibleDC(screen);
    HGDIOBJ old = SelectObject(mem, dib);
    memset(bitsv,0,(size_t)size*size*4);
    DrawIconEx(mem, 0, 0, icon, size, size, 0, NULL, DI_NORMAL);
    memcpy(out, bitsv, (size_t)size*size*4);
    SelectObject(mem, old);
    DeleteDC(mem);
    DeleteObject(dib);
    ReleaseDC(NULL,screen);
    int hasAlpha=0, hasColor=0;
    for (int i=0;i<size*size;i++){ unsigned char a=out[i*4+3]; if(a) hasAlpha=1; if(out[i*4+0]||out[i*4+1]||out[i*4+2]) hasColor=1; }
    if (!hasAlpha && hasColor) { for(int i=0;i<size*size;i++) out[i*4+3]=255; }
    return TRUE;
}

static DWORD rle_pack(const unsigned char *in, DWORD inLen, unsigned char *out, DWORD outCap) {
    /* simple RLE: [count(1-255)][4 bytes pixel] for runs, [0][count(1-255)][raw pixels...] for literals */
    DWORD i=0, o=0;
    while (i + 4 <= inLen) {
        DWORD run = 1;
        while (i + (run+1)*4 <= inLen && run < 255 &&
               memcmp(in+i, in+i+run*4, 4)==0) run++;
        if (run >= 2) {
            if (o + 5 > outCap) return 0;
            out[o++] = (unsigned char)run;
            memcpy(out+o, in+i, 4); o += 4;
            i += run*4;
        } else {
            /* literal run */
            DWORD lit = 1;
            while (i + (lit)*4 <= inLen && lit < 255) {
                DWORD nextRun = 1;
                if (i + (lit+1)*4 <= inLen) {
                    while (i + (lit+nextRun)*4 <= inLen && nextRun < 3 && memcmp(in+i+(lit-1)*4, in+i+(lit+nextRun-1)*4,4)==0) nextRun++;
                }
                /* break when we see a run */
                if (lit >= 2 && i + (lit+1)*4 <= inLen && memcmp(in+i+(lit-1)*4, in+i+lit*4,4)==0) { lit--; break; }
                /* detect upcoming run of 3 */
                if (i + (lit+2)*4 <= inLen && memcmp(in+i+lit*4, in+i+(lit+1)*4,4)==0 && memcmp(in+i+lit*4,in+i+(lit+2)*4,4)==0) break;
                lit++;
            }
            if (lit == 0) lit = 1;
            if (i + lit*4 > inLen) lit = (inLen - i)/4;
            if (lit == 0) break;
            if (o + 2 + lit*4 > outCap) return 0;
            out[o++] = 0;
            out[o++] = (unsigned char)lit;
            memcpy(out+o, in+i, lit*4); o += lit*4;
            i += lit*4;
        }
    }
    return o;
}
static DWORD rle_unpack(const unsigned char *in, DWORD inLen, unsigned char *out, DWORD outCap) {
    DWORD i=0,o=0;
    while (i < inLen && o < outCap) {
        unsigned char tag = in[i++];
        if (tag == 0) {
            if (i >= inLen) break;
            DWORD lit = in[i++];
            DWORD bytes = lit*4;
            if (i+bytes > inLen || o+bytes > outCap) break;
            memcpy(out+o, in+i, bytes); i+=bytes; o+=bytes;
        } else {
            DWORD run = tag;
            if (i+4 > inLen) break;
            for (DWORD r=0;r<run && o+4 <= outCap; r++) { memcpy(out+o, in+i, 4); o+=4; }
            i+=4;
        }
    }
    return o;
}

static CRITICAL_SECTION g_icon_cs;
static bool g_icon_cs_init = false;
static volatile LONG g_iconq_busy = 0;
static WCHAR g_iconq_path[MAX_PATH];
static int g_iconq_size = 0;

static BOOL icon_read_at(HANDLE f, DWORD off, void *buf, DWORD len) {
    OVERLAPPED ov; ZeroMemory(&ov,sizeof(ov)); ov.Offset = off;
    DWORD rd=0; return ReadFile(f, buf, len, &rd, &ov) && rd == len;
}
static BOOL icon_write_at(HANDLE f, DWORD off, const void *buf, DWORD len) {
    OVERLAPPED ov; ZeroMemory(&ov,sizeof(ov)); ov.Offset = off;
    DWORD wr=0; return WriteFile(f, buf, len, &wr, &ov) && wr == len;
}

/* Keep the newest 70% by last_used and rewrite the pack (VIC3). Called only
   when the cache is full, so it is rare. */
static void icon_disk_compact(void) {
    if (g_icon_disk_count <= 0) return;
    WCHAR p[MAX_PATH]; get_cache_file_path(p, MAX_PATH);
    HANDLE f = CreateFileW(p, GENERIC_READ, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD sz = GetFileSize(f, NULL);
    if (sz == INVALID_FILE_SIZE || sz < 8) { CloseHandle(f); return; }
    unsigned char *all = (unsigned char*)malloc(sz);
    if (!all) { CloseHandle(f); return; }
    DWORD rd=0;
    if (!ReadFile(f, all, sz, &rd, NULL) || rd != sz) { free(all); CloseHandle(f); return; }
    CloseHandle(f);
    int keepCount = g_icon_disk_count - (g_icon_disk_count*30)/100;
    if (keepCount < 1) keepCount = 1;
    if (keepCount > g_icon_disk_count) keepCount = g_icon_disk_count;
    IconDiskIndex *kept = (IconDiskIndex*)malloc(sizeof(IconDiskIndex)*keepCount);
    char *used = (char*)calloc(g_icon_disk_count, 1);
    if (!kept || !used) { free(kept); free(used); free(all); return; }
    int kn = 0;
    for (int k=0;k<keepCount;k++) {
        int best = -1;
        for (int i=0;i<g_icon_disk_count;i++) if (!used[i]) {
            if (best < 0 || g_icon_disk[i].last_used > g_icon_disk[best].last_used) best = i;
        }
        if (best < 0) break;
        used[best] = 1; kept[kn++] = g_icon_disk[best];
    }
    free(used);
    WCHAR tmp[MAX_PATH]; wsprintfW(tmp, L"%s.tmp", p);
    HANDLE o = CreateFileW(tmp, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (o == INVALID_HANDLE_VALUE) { free(kept); free(all); return; }
    DWORD wr=0; WriteFile(o, "VIC3", 4, &wr, NULL);
    DWORD off = 4;
    int written = 0;
    for (int k=0;k<kn;k++) {
        DWORD recOff = kept[k].offset - 28;
        if (recOff + 28 + kept[k].len > sz) continue;
        unsigned long long hv = kept[k].hash;
        int canon = ICON_CANON; int wv = kept[k].w, hv2 = kept[k].h;
        DWORD dl = kept[k].len, usedv = kept[k].last_used;
        WriteFile(o, &hv, 8, &wr, NULL); WriteFile(o, &canon, 4, &wr, NULL);
        WriteFile(o, &wv, 4, &wr, NULL); WriteFile(o, &hv2, 4, &wr, NULL);
        WriteFile(o, &dl, 4, &wr, NULL); WriteFile(o, &usedv, 4, &wr, NULL);
        WriteFile(o, all + recOff + 28, dl, &wr, NULL);
        kept[written] = kept[k];
        kept[written].offset = off + 28; kept[written].len = dl;
        off += 28 + dl;
        written++;
    }
    CloseHandle(o);
    free(all);
    icon_pack_close();
    if (!MoveFileExW(tmp, p, MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tmp); free(kept); return;
    }
    for (int k=0;k<written;k++) g_icon_disk[k] = kept[k];
    g_icon_disk_count = written;
    free(kept);
}

static HICON icon_disk_load(unsigned long long hashv) {
    HICON hIcon = NULL;
    if (g_icon_cs_init) EnterCriticalSection(&g_icon_cs);
    icon_disk_ensure_loaded();
    int found = -1;
    for (int i=g_icon_disk_count-1;i>=0;i--) if (g_icon_disk[i].hash == hashv) { found = i; break; }
    if (found < 0) { if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs); return NULL; }
    IconDiskIndex e = g_icon_disk[found];
    e.last_used = ++g_icon_use_seq;
    g_icon_disk[found].last_used = e.last_used;

    WCHAR p[MAX_PATH]; get_cache_file_path(p, MAX_PATH);
    HANDLE f;
    if (g_cfg.opt_icon_io) {
        if (g_icon_pack == INVALID_HANDLE_VALUE)
            g_icon_pack = CreateFileW(p, GENERIC_READ|GENERIC_WRITE, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        f = g_icon_pack;
    } else {
        f = CreateFileW(p, GENERIC_READ|GENERIC_WRITE, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    }
    if (f != INVALID_HANDLE_VALUE) {
        icon_write_at(f, e.offset - 4, &e.last_used, 4);
        unsigned char *buf = (unsigned char*)malloc(e.len);
        if (buf) {
            if (icon_read_at(f, e.offset, buf, e.len)) {
                DWORD rawBytes = (DWORD)(e.w*e.h*4);
                if (e.len > 4) {
                    DWORD flags = 0; memcpy(&flags, buf, 4);
                    if (flags == 1) {
                        unsigned char *raw = (unsigned char*)malloc(rawBytes);
                        if (raw) {
                            DWORD got = rle_unpack(buf+4, e.len-4, raw, rawBytes);
                            if (got == rawBytes) hIcon = icon_from_bgra(raw, e.w, e.h);
                            free(raw);
                        }
                    } else if (flags == 0 && e.len == rawBytes + 4) {
                        hIcon = icon_from_bgra(buf+4, e.w, e.h);
                    }
                }
            }
            free(buf);
        }
        if (!g_cfg.opt_icon_io) CloseHandle(f);
    }
    if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs);
    return hIcon;
}

static void icon_disk_save(unsigned long long hashv, HICON icon) {
    if (g_icon_cs_init) EnterCriticalSection(&g_icon_cs);
    icon_disk_ensure_loaded();
    for (int i=0;i<g_icon_disk_count;i++) {
        if (g_icon_disk[i].hash == hashv) {
            DWORD used = ++g_icon_use_seq;
            g_icon_disk[i].last_used = used;
            WCHAR p[MAX_PATH]; get_cache_file_path(p, MAX_PATH);
            HANDLE hf = CreateFileW(p, GENERIC_WRITE, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
            if (hf != INVALID_HANDLE_VALUE) { icon_write_at(hf, g_icon_disk[i].offset - 4, &used, 4); CloseHandle(hf); }
            if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs);
            return;
        }
    }
    int bytes = ICON_CANON*ICON_CANON*4;
    unsigned char *raw = (unsigned char*)malloc(bytes);
    unsigned char *packed = (unsigned char*)malloc((size_t)bytes*2 + 64);
    if (!raw || !packed) { free(raw); free(packed); if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs); return; }
    if (!icon_to_bgra(icon, ICON_CANON, raw, bytes)) { free(raw); free(packed); if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs); return; }
    DWORD packedLen = rle_pack(raw, bytes, packed, (DWORD)bytes*2 + 64);
    free(raw);
    if (packedLen == 0) { free(packed); if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs); return; }
    DWORD dataLen = packedLen + 4;

    WCHAR p[MAX_PATH]; get_cache_file_path(p, MAX_PATH);
    HANDLE f;
    bool shared = g_cfg.opt_icon_io;
    if (shared) {
        if (g_icon_pack == INVALID_HANDLE_VALUE)
            g_icon_pack = CreateFileW(p, GENERIC_READ|GENERIC_WRITE, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        f = g_icon_pack;
    } else {
        f = CreateFileW(p, GENERIC_READ|GENERIC_WRITE, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    }
    if (f == INVALID_HANDLE_VALUE) { free(packed); if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs); return; }
    DWORD sz = GetFileSize(f, NULL);
    if (sz == INVALID_FILE_SIZE) sz = 0;
    if (sz < 4) {
        DWORD wr=0; icon_write_at(f, 0, "VIC3", 4);
        sz = 4;
    }
    if (g_icon_disk_count >= ICON_DISK_MAX || sz + 28 + dataLen > ICON_DISK_MAX_BYTES) {
        if (!shared) CloseHandle(f);
        icon_disk_compact();
        if (g_icon_disk_count >= ICON_DISK_MAX) { free(packed); if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs); return; }
        if (shared) {
            if (g_icon_pack == INVALID_HANDLE_VALUE)
                g_icon_pack = CreateFileW(p, GENERIC_READ|GENERIC_WRITE, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
            f = g_icon_pack;
        } else {
            f = CreateFileW(p, GENERIC_READ|GENERIC_WRITE, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        }
        if (f == INVALID_HANDLE_VALUE) { free(packed); if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs); return; }
        sz = GetFileSize(f, NULL); if (sz == INVALID_FILE_SIZE || sz < 4) sz = 4;
    }
    DWORD used = ++g_icon_use_seq;
    DWORD recLen = 28 + dataLen;
    unsigned char *rec = (unsigned char*)malloc(recLen);
    if (!rec) { free(packed); if (!shared) CloseHandle(f); if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs); return; }
    int canon = ICON_CANON, wv = ICON_CANON, hv = ICON_CANON;
    DWORD flags = 1;
    memcpy(rec, &hashv, 8);
    memcpy(rec+8, &canon, 4);
    memcpy(rec+12, &wv, 4);
    memcpy(rec+16, &hv, 4);
    memcpy(rec+20, &dataLen, 4);
    memcpy(rec+24, &used, 4);
    memcpy(rec+28, &flags, 4);
    memcpy(rec+32, packed, packedLen);
    DWORD wr=0;
    BOOL ok = icon_write_at(f, sz, rec, recLen);
    if (!shared) CloseHandle(f);
    free(rec); free(packed);
    if (ok && g_icon_disk_count < ICON_DISK_MAX) {
        int i = g_icon_disk_count++;
        g_icon_disk[i].hash = hashv;
        g_icon_disk[i].offset = sz + 28;
        g_icon_disk[i].len = dataLen;
        g_icon_disk[i].w = ICON_CANON;
        g_icon_disk[i].h = ICON_CANON;
        g_icon_disk[i].last_used = used;
    }
    if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs);
}
static HICON icon_ram_get(const WCHAR *pathW, int wantSize) {
    HICON out = NULL;
    if (g_icon_cs_init) EnterCriticalSection(&g_icon_cs);
    for (int i=0;i<g_icon_cache_count;i++) {
        if (g_icon_cache[i].size == wantSize && lstrcmpiW(g_icon_cache[i].path, pathW)==0) { g_icon_cache[i].tick = GetTickCount(); out = CopyIcon(g_icon_cache[i].icon); break; }
    }
    if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs);
    return out;
}
static void icon_ram_put(const WCHAR *pathW, int wantSize, HICON icon) {
    if (!icon) return;
    if (g_icon_cs_init) EnterCriticalSection(&g_icon_cs);
    for (int i=0;i<g_icon_cache_count;i++) {
        if (g_icon_cache[i].size == wantSize && lstrcmpiW(g_icon_cache[i].path, pathW)==0) { g_icon_cache[i].tick = GetTickCount(); if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs); return; }
    }
    if (g_icon_cache_count < ICON_CACHE_MAX) {
        lstrcpynW(g_icon_cache[g_icon_cache_count].path, pathW, MAX_PATH);
        g_icon_cache[g_icon_cache_count].size = wantSize;
        g_icon_cache[g_icon_cache_count].icon = CopyIcon(icon);
        g_icon_cache[g_icon_cache_count].tick = GetTickCount();
        g_icon_cache_count++;
    } else {
        int ev=0; DWORD best=g_icon_cache[0].tick;
        for(int i=1;i<g_icon_cache_count;i++){ if(g_icon_cache[i].tick < best){best=g_icon_cache[i].tick; ev=i;} }
        if (g_icon_cache[ev].icon) DestroyIcon(g_icon_cache[ev].icon);
        lstrcpynW(g_icon_cache[ev].path, pathW, MAX_PATH);
        g_icon_cache[ev].size = wantSize;
        g_icon_cache[ev].icon = CopyIcon(icon);
        g_icon_cache[ev].tick = GetTickCount();
    }
    if (g_icon_cs_init) LeaveCriticalSection(&g_icon_cs);
}

static HICON extract_file_icon_sys(const WCHAR *pathW, int wantSize) {
    static PFN_SHGetFileInfoW pSHGetFileInfoW = NULL;
    static PFN_ExtractIconExW pExtractIconExW = NULL;
    static PFN_PrivateExtractIconsW pPrivateExtractIconsW = NULL;
    static bool tried = false;
    if (!tried) {
        HMODULE s=LoadLibraryW(L"shell32.dll");
        HMODULE u=LoadLibraryW(L"user32.dll");
        if(s) { pSHGetFileInfoW=(PFN_SHGetFileInfoW)GetProcAddress(s,"SHGetFileInfoW"); pExtractIconExW=(PFN_ExtractIconExW)GetProcAddress(s,"ExtractIconExW"); }
        if(u) { pPrivateExtractIconsW=(PFN_PrivateExtractIconsW)GetProcAddress(u,"PrivateExtractIconsW"); }
        tried=true;
    }
    HICON result = NULL;
    const WCHAR *ext = wcsrchr(pathW, L'.');
    WCHAR el[8]; el[0]=0; if (ext) str_lower_copy(el, ext, 8);
    bool exeLike = (ext && (wcscmp(el,L".exe")==0 || wcscmp(el,L".ico")==0 || wcscmp(el,L".lnk")==0));
    if (!result && pPrivateExtractIconsW && exeLike) {
        HICON h = NULL; UINT id=0; UINT n = pPrivateExtractIconsW(pathW, 0, wantSize, wantSize, &h, &id, 1, 0);
        if (n > 0 && h) result = h;
    }
    if (!result && pExtractIconExW && exeLike) {
        HICON large=NULL, sm=NULL; UINT n = pExtractIconExW(pathW, 0, &large, &sm, 1);
        if (n > 0) { if (large) { result = large; if (sm) DestroyIcon(sm); } else if (sm) result = sm; }
    }
    if (!result && pSHGetFileInfoW) {
        MY_SHFILEINFOW sfi; ZeroMemory(&sfi,sizeof(sfi));
        UINT flags = SHGFI_ICON | (wantSize<=16?SHGFI_SMALLICON:SHGFI_LARGEICON);
        DWORD_PTR r = pSHGetFileInfoW(pathW, 0, &sfi, sizeof(sfi), flags);
        if (r == 0) { DWORD attrs = FILE_ATTRIBUTE_NORMAL; r = pSHGetFileInfoW(pathW, attrs, &sfi, sizeof(sfi), flags | SHGFI_USEFILEATTRIBUTES); }
        if (r!=0) result = sfi.hIcon;
    }
    return result;
}

static DWORD WINAPI icon_load_thread(LPVOID lp) {
    (void)lp;
    WCHAR pathW[MAX_PATH]; int size = 0;
    lstrcpynW(pathW, g_iconq_path, MAX_PATH); size = g_iconq_size;
    InterlockedExchange(&g_iconq_busy, 0);
    if (pathW[0] && size > 0) {
        unsigned long long hpath = hash_path_size(pathW, 0); /* canonical: path only */
        HICON h = extract_file_icon_sys(pathW, ICON_CANON);
        if (h) { icon_disk_save(hpath, h); icon_ram_put(pathW, ICON_CANON, h); DestroyIcon(h); if (g_hwnd) PostMessageW(g_hwnd, WM_ICON_READY, 0, 0); }
    }
    return 0;
}
static void queue_icon_load(const WCHAR *pathW, int wantSize) {
    (void)wantSize;
    if (!pathW || !pathW[0]) return;
    if (InterlockedCompareExchange(&g_iconq_busy, 1, 0) != 0) return;
    lstrcpynW(g_iconq_path, pathW, MAX_PATH); g_iconq_size = ICON_CANON;
    HANDLE th = CreateThread(NULL, 0, icon_load_thread, NULL, 0, NULL);
    if (th) CloseHandle(th); else InterlockedExchange(&g_iconq_busy, 0);
}

static HICON get_file_icon(const WCHAR *pathW, int wantSize) {
    (void)wantSize;
    HICON cached = icon_ram_get(pathW, ICON_CANON);
    if (cached) return cached;
    unsigned long long hpath = hash_path_size(pathW, 0);
    HICON disk = icon_disk_load(hpath);
    if (disk) { icon_ram_put(pathW, ICON_CANON, disk); return disk; }
    queue_icon_load(pathW, ICON_CANON);
    return NULL;
}

static void get_exe_dir(WCHAR *out, DWORD cap) {
    DWORD n = GetModuleFileNameW(NULL, out, cap);
    if (n == 0 || n >= cap) { out[0]=0; return; }
    for (int i=(int)n-1;i>=0;i--) { if (out[i]=='\\' || out[i]=='/') { out[i]=0; return; } }
}
static void get_config_path(WCHAR *out, DWORD cap) {
    WCHAR dir[MAX_PATH]; get_exe_dir(dir, MAX_PATH);
    wsprintfW(out, L"%s\\config.json", dir);
}

static int json_get_bool(const char *s, const char *key, int defv) {
    char pat[128]; wsprintfA(pat, "\"%s\"", key);
    const char *p = strstr(s, pat); if(!p) return defv;
    p = strchr(p, ':'); if(!p) return defv; p++;
    while(*p==' '||*p=='\t'||*p=='\r'||*p=='\n') p++;
    if (strncmp(p,"true",4)==0) return 1;
    if (strncmp(p,"false",5)==0) return 0;
    return defv;
}
static int json_get_int(const char *s, const char *key, int defv) {
    char pat[128]; wsprintfA(pat, "\"%s\"", key);
    const char *p = strstr(s, pat); if(!p) return defv;
    p = strchr(p, ':'); if(!p) return defv; p++;
    while(*p==' '||*p=='\t'||*p=='\r'||*p=='\n') p++;
    return atoi(p);
}

static void config_load(void) {
    WCHAR path[MAX_PATH]; get_config_path(path, MAX_PATH);
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD sz = GetFileSize(f, NULL);
    if (sz == INVALID_FILE_SIZE || sz == 0 || sz > 1024*64) { CloseHandle(f); return; }
    char *buf = (char*)HeapAlloc(GetProcessHeap(), 0, sz+1);
    if(!buf){ CloseHandle(f); return; }
    DWORD rd=0; ReadFile(f, buf, sz, &rd, NULL); buf[rd]=0; CloseHandle(f);
    g_cfg.show_recents = json_get_bool(buf, "show_recents", 1) != 0;
    g_cfg.run_at_startup = json_get_bool(buf, "run_at_startup", 0) != 0;
    g_cfg.animations_enabled = json_get_bool(buf, "animations_enabled", 1) != 0;
    g_cfg.show_pins = json_get_bool(buf, "show_pins", 1) != 0;
    g_cfg.private_mode = json_get_bool(buf, "private_mode", 0) != 0;
    g_cfg.ui_scale = json_get_int(buf, "ui_scale", 100);
    g_cfg.accent_r = json_get_int(buf, "accent_r", 86);
    g_cfg.accent_g = json_get_int(buf, "accent_g", 156);
    g_cfg.accent_b = json_get_int(buf, "accent_b", 255);
    g_cfg.search_provider = json_get_int(buf, "search_provider", 0);
    g_cfg.hotkey_mod = (UINT)json_get_int(buf, "hotkey_mod", (int)MOD_ALT);
    g_cfg.hotkey_vk = (UINT)json_get_int(buf, "hotkey_vk", (int)VK_SPACE);
    g_cfg.window_alpha = json_get_int(buf, "window_alpha", 96);
    g_cfg.calc_enabled = json_get_bool(buf, "calc_enabled", true);
    g_cfg.calc_degrees = json_get_bool(buf, "calc_degrees", true);
    g_cfg.conversions_enabled = json_get_bool(buf, "conversions_enabled", true);
    g_cfg.fuzzy_search = json_get_bool(buf, "fuzzy_search", false);
    g_cfg.currency_online = json_get_bool(buf, "currency_online", false);
    g_cfg.folder_sizes = json_get_bool(buf, "folder_sizes", false) != 0;
    g_cfg.optimize = json_get_bool(buf, "optimize", false) != 0;
    g_cfg.opt_render_buf = json_get_bool(buf, "opt_render_buf", false) != 0;
    g_cfg.opt_gdi_cache = json_get_bool(buf, "opt_gdi_cache", false) != 0;
    g_cfg.opt_icon_io = json_get_bool(buf, "opt_icon_io", false) != 0;
    g_cfg.opt_caret = json_get_bool(buf, "opt_caret", false) != 0;
    g_cfg.opt_static_mem = json_get_bool(buf, "opt_static_mem", false) != 0;
    g_cfg.opt_worker = json_get_bool(buf, "opt_worker", false) != 0;
    g_cfg.opt_buckets = json_get_bool(buf, "opt_buckets", false) != 0;
    if (g_cfg.ui_scale < 85) g_cfg.ui_scale = 85;
    if (g_cfg.ui_scale > 125) g_cfg.ui_scale = 125;
    if (g_cfg.accent_r < 0) g_cfg.accent_r = 0; if (g_cfg.accent_r > 255) g_cfg.accent_r = 255;
    if (g_cfg.accent_g < 0) g_cfg.accent_g = 0; if (g_cfg.accent_g > 255) g_cfg.accent_g = 255;
    if (g_cfg.accent_b < 0) g_cfg.accent_b = 0; if (g_cfg.accent_b > 255) g_cfg.accent_b = 255;
    if (g_cfg.search_provider < 0 || g_cfg.search_provider > 3) g_cfg.search_provider = 0;
    if (g_cfg.hotkey_vk == 0) g_cfg.hotkey_vk = VK_SPACE;
    if (g_cfg.hotkey_mod == 0) g_cfg.hotkey_mod = MOD_ALT;
    if (g_cfg.window_alpha < 40) g_cfg.window_alpha = 40;
    if (g_cfg.window_alpha > 100) g_cfg.window_alpha = 100;
    HeapFree(GetProcessHeap(), 0, buf);
}

static void config_save(void) {
    WCHAR path[MAX_PATH]; get_config_path(path, MAX_PATH);
    char buf[1536];
    wsprintfA(buf, "{\r\n  \"show_recents\": %s,\r\n  \"run_at_startup\": %s,\r\n  \"animations_enabled\": %s,\r\n  \"show_pins\": %s,\r\n  \"private_mode\": %s,\r\n  \"ui_scale\": %d,\r\n  \"accent_r\": %d,\r\n  \"accent_g\": %d,\r\n  \"accent_b\": %d,\r\n  \"search_provider\": %d,\r\n  \"hotkey_mod\": %u,\r\n  \"hotkey_vk\": %u,\r\n  \"window_alpha\": %d,\r\n  \"calc_enabled\": %s,\r\n  \"calc_degrees\": %s,\r\n  \"conversions_enabled\": %s,\r\n  \"fuzzy_search\": %s,\r\n  \"currency_online\": %s,\r\n  \"folder_sizes\": %s,\r\n  \"optimize\": %s,\r\n  \"opt_render_buf\": %s,\r\n  \"opt_gdi_cache\": %s,\r\n  \"opt_icon_io\": %s,\r\n  \"opt_caret\": %s,\r\n  \"opt_static_mem\": %s,\r\n  \"opt_worker\": %s,\r\n  \"opt_buckets\": %s\r\n}\r\n",
        g_cfg.show_recents?"true":"false",
        g_cfg.run_at_startup?"true":"false",
        g_cfg.animations_enabled?"true":"false",
        g_cfg.show_pins?"true":"false",
        g_cfg.private_mode?"true":"false",
        g_cfg.ui_scale, g_cfg.accent_r, g_cfg.accent_g, g_cfg.accent_b, g_cfg.search_provider, (unsigned)g_cfg.hotkey_mod, (unsigned)g_cfg.hotkey_vk,
        g_cfg.window_alpha,
        g_cfg.calc_enabled?"true":"false",
        g_cfg.calc_degrees?"true":"false",
        g_cfg.conversions_enabled?"true":"false",
        g_cfg.fuzzy_search?"true":"false",
        g_cfg.currency_online?"true":"false",
        g_cfg.folder_sizes?"true":"false",
        g_cfg.optimize?"true":"false",
        g_cfg.opt_render_buf?"true":"false",
        g_cfg.opt_gdi_cache?"true":"false",
        g_cfg.opt_icon_io?"true":"false",
        g_cfg.opt_caret?"true":"false",
        g_cfg.opt_static_mem?"true":"false",
        g_cfg.opt_worker?"true":"false",
        g_cfg.opt_buckets?"true":"false");
    HANDLE f = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD wr=0; WriteFile(f, buf, (DWORD)lstrlenA(buf), &wr, NULL); CloseHandle(f);
}

static void apply_startup_setting(void) {
    HKEY k=NULL;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, NULL, 0, KEY_SET_VALUE, NULL, &k, NULL) != ERROR_SUCCESS) return;
    if (g_cfg.run_at_startup) {
        WCHAR exe[MAX_PATH]; GetModuleFileNameW(NULL, exe, MAX_PATH);
        WCHAR cmd[MAX_PATH+4]; wsprintfW(cmd, L"\"%s\"", exe);
        RegSetValueExW(k, L"v0idrun", 0, REG_SZ, (BYTE*)cmd, (DWORD)((lstrlenW(cmd)+1)*sizeof(WCHAR)));
    } else {
        RegDeleteValueW(k, L"v0idrun");
    }
    RegCloseKey(k);
}

static void get_recents_path(WCHAR *out, DWORD cap) {
    WCHAR dir[MAX_PATH]; get_exe_dir(dir, MAX_PATH);
    wsprintfW(out, L"%s\\recents.txt", dir);
}

static void recents_save(void) {
    WCHAR path[MAX_PATH]; get_recents_path(path, MAX_PATH);
    HANDLE f = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    for (int i=0;i<g_recents_count;i++) {
        char line[2400];
        char name[512]; char pth[1200]; char kind[32];
        WideCharToMultiByte(CP_UTF8,0,g_recents[i].name,-1,name,sizeof(name),NULL,NULL);
        WideCharToMultiByte(CP_UTF8,0,g_recents[i].path,-1,pth,sizeof(pth),NULL,NULL);
        WideCharToMultiByte(CP_UTF8,0,g_recents[i].kind,-1,kind,sizeof(kind),NULL,NULL);
        wsprintfA(line, "%s\t%s\t%s\t%d\t%d\r\n", kind, name, pth, g_recents[i].pinned?1:0, g_recents[i].launch_count);
        DWORD wr=0; WriteFile(f,line,(DWORD)lstrlenA(line),&wr,NULL);
    }
    CloseHandle(f);
}

static bool is_recent_path(const WCHAR *pathW) {
    for (int i=0;i<g_recents_count;i++) if (lstrcmpiW(g_recents[i].path,pathW)==0) return true;
    return false;
}
static int recent_index_by_path(const WCHAR *pathW) {
    for (int i=0;i<g_recents_count;i++) if (lstrcmpiW(g_recents[i].path,pathW)==0) return i;
    return -1;
}
static int recent_launch_boost(const WCHAR *pathW) {
    int idx = recent_index_by_path(pathW);
    if (idx < 0) return 0;
    int c = g_recents[idx].launch_count;
    if (c > 20) c = 20;
    return c * 3 + (g_recents[idx].pinned ? 30 : 0);
}
static void recents_remove_path(const WCHAR *pathW) {
    int idx = recent_index_by_path(pathW);
    if (idx < 0) return;
    for (int i=idx;i<g_recents_count-1;i++) g_recents[i]=g_recents[i+1];
    g_recents_count--;
    if (g_recents_count < 0) g_recents_count = 0;
    ZeroMemory(&g_recents[g_recents_count], sizeof(Result));
    recents_save();
}
static void recents_set_pinned(const WCHAR *pathW, bool pinned) {
    int idx = recent_index_by_path(pathW);
    if (idx < 0) return;
    g_recents[idx].pinned = pinned;
    Result tmp[MAX_RECENTS]; int n=0;
    for(int i=0;i<g_recents_count;i++) if(g_recents[i].pinned) tmp[n++]=g_recents[i];
    for(int i=0;i<g_recents_count;i++) if(!g_recents[i].pinned) tmp[n++]=g_recents[i];
    for(int i=0;i<n;i++) g_recents[i]=tmp[i];
    recents_save();
}

static void recents_add(const WCHAR *name, const WCHAR *pathW, const WCHAR *kind) {
    if (!name || !pathW || !name[0] || !pathW[0]) return;
    int found = -1;
    for (int i=0;i<g_recents_count;i++) { if (lstrcmpiW(g_recents[i].path, pathW)==0) { found=i; break; } }
    bool wasPinned = false;
    if (found >= 0) {
        wasPinned = g_recents[found].pinned;
        Result tmp = g_recents[found];
        for (int i=found;i>0;i--) g_recents[i]=g_recents[i-1];
        g_recents[0]=tmp;
    } else {
        if (g_recents_count < MAX_RECENTS) g_recents_count++;
        for (int i=g_recents_count-1;i>0;i--) g_recents[i]=g_recents[i-1];
        ZeroMemory(&g_recents[0], sizeof(Result));
    }
    lstrcpynW(g_recents[0].name, name, MAX_PATH);
    lstrcpynW(g_recents[0].path, pathW, MAX_PATH);
    lstrcpynW(g_recents[0].kind, kind?kind:L"file", 16);
    g_recents[0].pinned = wasPinned;
    g_recents[0].launch_count++;
    if (!g_recents[0].pinned) {
        int insert = 0; while(insert < g_recents_count && g_recents[insert].pinned) insert++;
        if (insert > 1) {
            Result tmp = g_recents[0];
            for(int i=0;i<insert-1;i++) g_recents[i]=g_recents[i+1];
            g_recents[insert-1]=tmp;
        }
    }
    recents_save();
}

static void recents_load(void) {
    g_recents_count = 0;
    WCHAR path[MAX_PATH]; get_recents_path(path, MAX_PATH);
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD sz = GetFileSize(f, NULL);
    if (sz == INVALID_FILE_SIZE || sz == 0 || sz > 1024*256) { CloseHandle(f); return; }
    char *buf = (char*)HeapAlloc(GetProcessHeap(), 0, sz+1);
    if(!buf){ CloseHandle(f); return; }
    DWORD rd=0; ReadFile(f,buf,sz,&rd,NULL); buf[rd]=0; CloseHandle(f);
    char *line = buf;
    while (*line && g_recents_count < MAX_RECENTS) {
        char *eol = line; while(*eol && *eol!='\n' && *eol!='\r') eol++;
        char saved = *eol; *eol = 0;
        char *t1 = strchr(line,'\t');
        char *t2 = t1 ? strchr(t1+1,'\t') : NULL;
        char *t3 = t2 ? strchr(t2+1,'\t') : NULL;
        char *t4 = t3 ? strchr(t3+1,'\t') : NULL;
        if (t1 && t2) {
            *t1=0; *t2=0; if (t3) *t3=0; if (t4) *t4=0;
            Result *r = &g_recents[g_recents_count]; ZeroMemory(r,sizeof(Result));
            MultiByteToWideChar(CP_UTF8,0,line,-1,r->kind,16);
            MultiByteToWideChar(CP_UTF8,0,t1+1,-1,r->name,MAX_PATH);
            MultiByteToWideChar(CP_UTF8,0,t2+1,-1,r->path,MAX_PATH);
            if (t3) r->pinned = (atoi(t3+1) != 0);
            if (t4) r->launch_count = atoi(t4+1);
            if (r->launch_count < 0) r->launch_count = 0;
            if (r->name[0] && r->path[0]) g_recents_count++;
        }
        if (saved==0) break;
        *eol = saved;
        line = eol;
        while(*line=='\r'||*line=='\n') line++;
    }
    HeapFree(GetProcessHeap(),0,buf);
    { Result tmp[MAX_RECENTS]; int n=0; for(int i=0;i<g_recents_count;i++) if(g_recents[i].pinned) tmp[n++]=g_recents[i]; for(int i=0;i<g_recents_count;i++) if(!g_recents[i].pinned) tmp[n++]=g_recents[i]; for(int i=0;i<n;i++) g_recents[i]=tmp[i]; }
}

static int dpi(int v) { return (v * g_dpi * g_cfg.ui_scale) / (96 * 100); }

static void enable_dpi(void) {
    HMODULE u = GetModuleHandleW(L"user32.dll");
    if (u) {
        PFN_SPDAC p = (PFN_SPDAC)GetProcAddress(u, "SetProcessDpiAwarenessContext");
        if (p) { if (p((void*)-4)) return; }
        PFN_SPDA p2 = (PFN_SPDA)GetProcAddress(u, "SetProcessDPIAware");
        if (p2) p2();
    }
}
static int get_dpi_sys(void) {
    HMODULE u = GetModuleHandleW(L"user32.dll");
    if (u) { PFN_GDFD p = (PFN_GDFD)GetProcAddress(u, "GetDpiForSystem"); if (p) return (int)p(); }
    HDC dc = GetDC(NULL); int d = GetDeviceCaps(dc, 96); ReleaseDC(NULL, dc); return d ? d : 96;
}

static void tray_add(HWND hwnd) {
    ZeroMemory(&g_nid, sizeof(g_nid));
    g_nid.cbSize = sizeof(g_nid);
    g_nid.hWnd = hwnd;
    g_nid.uID = TRAY_ID;
    g_nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    g_nid.uCallbackMessage = WM_TRAY;
    g_nid.hIcon = g_icon ? g_icon : LoadIconW(NULL, MAKEINTRESOURCEW(32512));
    lstrcpynW(g_nid.szTip, L"v0idrun (Alt+Space)", 128);
    Shell_NotifyIconW(NIM_ADD, &g_nid);
}
static void tray_remove(void) { Shell_NotifyIconW(NIM_DELETE, &g_nid); }

static void tray_menu(HWND hwnd) {
    POINT p; GetCursorPos(&p);
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, ID_TRAY_SHOW, g_visible ? L"Hide" : L"Show");
    AppendMenuW(m, MF_STRING, ID_TRAY_SETTINGS, L"Settings");
    AppendMenuW(m, MF_STRING, ID_TRAY_REFRESH, L"Refresh Index");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m, MF_STRING, ID_TRAY_EXIT, L"Exit");
    SetForegroundWindow(hwnd);
    TrackPopupMenu(m, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, p.x, p.y, 0, hwnd, NULL);
    DestroyMenu(m);
}

static uint32_t clamp_u8(int v){ if(v<0) return 0; if(v>255) return 255; return (uint32_t)v; }
static COLORREF blend_rgb(COLORREF c, COLORREF bg, float t) {
    int r = (int)(GetRValue(bg) + (GetRValue(c)-GetRValue(bg))*t);
    int g = (int)(GetGValue(bg) + (GetGValue(c)-GetGValue(bg))*t);
    int b = (int)(GetBValue(bg) + (GetBValue(c)-GetBValue(bg))*t);
    if(r<0)r=0; if(r>255)r=255; if(g<0)g=0; if(g>255)g=255; if(b<0)b=0; if(b>255)b=255;
    return RGB(r,g,b);
}

static void fill_round_rect(uint32_t *px, int w, int h, int r, uint32_t bg, uint32_t border) {
    for (int y=0;y<h;y++){
        for (int x=0;x<w;x++){
            int inside = 1; int dx=0, dy=0;
            if (x < r && y < r) { dx = r-x-1; dy = r-y-1; if (dx*dx+dy*dy > r*r) inside=0; }
            else if (x >= w-r && y < r) { dx = x-(w-r); dy = r-y-1; if (dx*dx+dy*dy > r*r) inside=0; }
            else if (x < r && y >= h-r) { dx = r-x-1; dy = y-(h-r); if (dx*dx+dy*dy > r*r) inside=0; }
            else if (x >= w-r && y >= h-r) { dx = x-(w-r); dy = y-(h-r); if (dx*dx+dy*dy > r*r) inside=0; }
            if (!inside) { px[y*w+x] = 0; continue; }
            int border_px = 0;
            if (x==0||y==0||x==w-1||y==h-1) border_px=1;
            if (!border_px) {
                int r2 = r-1; if (r2<0) r2=0;
                if (x < r && y < r) { dx = r-x-1; dy = r-y-1; if (dx*dx+dy*dy > r2*r2) border_px=1; }
                else if (x >= w-r && y < r) { dx = x-(w-r); dy = r-y-1; if (dx*dx+dy*dy > r2*r2) border_px=1; }
                else if (x < r && y >= h-r) { dx = r-x-1; dy = y-(h-r); if (dx*dx+dy*dy > r2*r2) border_px=1; }
                else if (x >= w-r && y >= h-r) { dx = x-(w-r); dy = y-(h-r); if (dx*dx+dy*dy > r2*r2) border_px=1; }
            }
            px[y*w+x] = border_px ? border : bg;
        }
    }
}

/* Fill a rounded rectangle directly into the ARGB buffer with a chosen RGB
   and alpha. Used for row highlights so they share the panel's transparency
   instead of being promoted to content alpha by premultiply(). */
static void fill_round_rect_bg(uint32_t *px, int W, int H, int x0, int y0, int x1, int y1,
                               int r, uint32_t rgb, uint32_t a) {
    if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0;
    if (x1 > W) x1 = W; if (y1 > H) y1 = H;
    int rw = x1 - x0, rh = y1 - y0;
    if (rw <= 0 || rh <= 0) return;
    if (r > rw/2) r = rw/2; if (r > rh/2) r = rh/2;
    for (int y = 0; y < rh; y++) {
        for (int x = 0; x < rw; x++) {
            int inside = 1;
            int cx = -1, cy = -1;
            if (x < r && y < r) { cx = r-x-1; cy = r-y-1; }
            else if (x >= rw-r && y < r) { cx = x-(rw-r); cy = r-y-1; }
            else if (x < r && y >= rh-r) { cx = r-x-1; cy = y-(rh-r); }
            else if (x >= rw-r && y >= rh-r) { cx = x-(rw-r); cy = y-(rh-r); }
            if (cx >= 0 && cx*cx + cy*cy > r*r) inside = 0;
            if (!inside) continue;
            px[(y0+y)*W + (x0+x)] = (a << 24) | rgb;
        }
    }
}

static void clear_sel(void){ g_sel_anchor = -1; }
static bool has_sel(void){ return g_sel_anchor >= 0 && g_sel_anchor != g_caret; }
static void sel_range(int *a, int *b){ int s=g_sel_anchor, e=g_caret; if(s<0){*a=*b=g_caret; return;} if(s>e){int t=s;s=e;e=t;} *a=s; *b=e; }
static void delete_sel(void){ if(!has_sel()) return; int a,b; sel_range(&a,&b); memmove(g_input+a, g_input+b, sizeof(WCHAR)*(g_input_len-b+1)); g_input_len -= (b-a); g_caret=a; clear_sel(); }
static void ensure_sel(bool shift){ if(shift){ if(g_sel_anchor<0) g_sel_anchor=g_caret; } else { clear_sel(); } }
static void clamp_caret(void){ if(g_caret<0) g_caret=0; if(g_caret>g_input_len) g_caret=g_input_len; }

static void copy_text_clipboard(const WCHAR *text) {
    if (!text) return;
    int len = lstrlenW(text);
    if (!OpenClipboard(g_hwnd)) return;
    EmptyClipboard();
    HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, (len+1)*sizeof(WCHAR));
    if (h) {
        WCHAR *p = (WCHAR*)GlobalLock(h);
        if (p) { memcpy(p, text, (len+1)*sizeof(WCHAR)); GlobalUnlock(h); SetClipboardData(CF_UNICODETEXT, h); }
        else GlobalFree(h);
    }
    CloseClipboard();
}

static void copy_sel(void){
    if(!has_sel()) return; int a,b; sel_range(&a,&b);
    if(!OpenClipboard(g_hwnd)) return;
    EmptyClipboard();
    int chars = b-a;
    HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, (chars+1)*sizeof(WCHAR));
    if(h){ WCHAR *p=(WCHAR*)GlobalLock(h); memcpy(p,g_input+a,chars*sizeof(WCHAR)); p[chars]=0; GlobalUnlock(h); SetClipboardData(CF_UNICODETEXT,h); }
    CloseClipboard();
}
static void cut_sel(void){ if(!has_sel()) return; copy_sel(); push_undo(); delete_sel(); }
static void paste_clip(void){
    if(!OpenClipboard(g_hwnd)) return;
    HGLOBAL h = GetClipboardData(CF_UNICODETEXT);
    if(h){ WCHAR *p=(WCHAR*)GlobalLock(h); if(p){
        if(has_sel()) delete_sel();
        int plen = (int)wcslen(p);
        /* filter CR/LF */
        WCHAR tmp[1024]; int j=0; for(int i=0;i<plen && j<1023;i++){ if(p[i]=='\r'||p[i]=='\n') continue; tmp[j++]=p[i]; } tmp[j]=0; plen=j;
        int space = 1023 - g_input_len;
        if(plen>space) plen=space;
        if(plen>0){ memmove(g_input+g_caret+plen, g_input+g_caret, sizeof(WCHAR)*(g_input_len-g_caret+1)); memcpy(g_input+g_caret,tmp,plen*sizeof(WCHAR)); g_caret+=plen; g_input_len+=plen; g_input[g_input_len]=0; }
    } GlobalUnlock(h); }
    CloseClipboard();
}
static void select_all(void){ g_sel_anchor=0; g_caret=g_input_len; }

static int is_word_char(WCHAR c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_' || c > 127;
}
static void select_word_at(int idx) {
    if (g_input_len <= 0) return;
    if (idx < 0) idx = 0; if (idx > g_input_len) idx = g_input_len;
    int l = idx; int r = idx;
    /* if clicked on a non-word char, try left */
    if (l > 0 && !is_word_char(g_input[l]) && is_word_char(g_input[l-1])) l--;
    if (l < g_input_len && is_word_char(g_input[l])) {
        while (l > 0 && is_word_char(g_input[l-1])) l--;
        while (r < g_input_len && is_word_char(g_input[r])) r++;
    } else {
        /* select punctuation/space run */
        WCHAR c = (l < g_input_len) ? g_input[l] : 0;
        if (c == ' ' || c == '\t') {
            while (l > 0 && (g_input[l-1]==' '||g_input[l-1]=='\t')) l--;
            while (r < g_input_len && (g_input[r]==' '||g_input[r]=='\t')) r++;
        } else if (c) {
            while (l > 0 && !is_word_char(g_input[l-1]) && g_input[l-1] != ' ' && g_input[l-1] != '\t') l--;
            while (r < g_input_len && !is_word_char(g_input[r]) && g_input[r] != ' ' && g_input[r] != '\t') r++;
        }
    }
    g_sel_anchor = l; g_caret = r;
}
static int content_alpha_for_bg(int bgA);
static void premultiply(uint32_t *px, int w, int h, int globalA) {
    int textA = content_alpha_for_bg(globalA);
    for (int i=0;i<w*h;i++){
        uint32_t p = px[i];
        uint8_t b = (uint8_t)(p & 0xFF);
        uint8_t g = (uint8_t)((p>>8) & 0xFF);
        uint8_t r = (uint8_t)((p>>16) & 0xFF);
        uint8_t a = (uint8_t)((p>>24) & 0xFF);
        /* GDI-drawn content has alpha 0 but RGB set: make it more opaque than background */
        if (a == 0 && (r||g||b)) a = (uint8_t)textA;
        /* background/border were set to globalA; keep. any other alpha clamp to textA */
        if (a > (uint8_t)textA) a = (uint8_t)textA;
        uint8_t pr = (uint8_t)((r * a) / 255);
        uint8_t pg = (uint8_t)((g * a) / 255);
        uint8_t pb = (uint8_t)((b * a) / 255);
        px[i] = (uint32_t)pb | ((uint32_t)pg<<8) | ((uint32_t)pr<<16) | ((uint32_t)a<<24);
    }
}

static void draw_svg_icon_mem(HDC hdc, int x, int y, int size, const char *svg, BYTE alpha); /* fwd */

static void draw_settings_icon(HDC hdc, int cx, int cy, int size, COLORREF col) {
    char svg[1200];
    char hex[8];
    static const char *hx="0123456789ABCDEF";
    hex[0]=hx[(GetRValue(col)>>4)&15]; hex[1]=hx[GetRValue(col)&15];
    hex[2]=hx[(GetGValue(col)>>4)&15]; hex[3]=hx[GetGValue(col)&15];
    hex[4]=hx[(GetBValue(col)>>4)&15]; hex[5]=hx[GetBValue(col)&15]; hex[6]=0;
    /* simple clean gear */
    sprintf(svg,
        "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'>"
        "<path fill='#%s' d='M10.4 2.5h3.2l.5 2.2c.5.2 1 .4 1.5.7l2-.9 2.3 2.3-.9 2c.3.5.5 1 .7 1.5l2.2.5v3.2l-2.2.5c-.2.5-.4 1-.7 1.5l.9 2-2.3 2.3-2-.9c-.5.3-1 .5-1.5.7l-.5 2.2h-3.2l-.5-2.2c-.5-.2-1-.4-1.5-.7l-2 .9-2.3-2.3.9-2c-.3-.5-.5-1-.7-1.5L2 13.6v-3.2l2.2-.5c.2-.5.4-1 .7-1.5l-.9-2L6.3 4l2 .9c.5-.3 1-.5 1.5-.7l.6-1.7z'/>"
        "<circle cx='12' cy='12' r='3.2' fill='#111318'/>"
        "</svg>", hex);
    draw_svg_icon_mem(hdc, cx - size/2, cy - size/2, size, svg, 255);
}

/* ---- SVG icon rendering (nanosvg) ---- */
typedef struct { int id; int size; HBITMAP bmp; int w; int h; } SvgCacheEntry;
static SvgCacheEntry g_svg_cache[64];
static int g_svg_cache_count = 0;

static const char *svg_icon_apps(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><rect x='3' y='3' width='7' height='7' rx='1.5' fill='#7DD3FC'/><rect x='14' y='3' width='7' height='7' rx='1.5' fill='#A78BFA'/><rect x='3' y='14' width='7' height='7' rx='1.5' fill='#34D399'/><rect x='14' y='14' width='7' height='7' rx='1.5' fill='#FBBF24'/></svg>"; }
static const char *svg_icon_files(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><path d='M7 3h6l4 4v12a2 2 0 0 1-2 2H7a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2z' fill='#60A5FA'/><path d='M13 3v4h4' fill='#93C5FD'/><path d='M8 12h8M8 16h6' stroke='#DBEAFE' stroke-width='1.4' stroke-linecap='round'/></svg>"; }
static const char *svg_icon_folders(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><path d='M3 7a2 2 0 0 1 2-2h4l2 2h8a2 2 0 0 1 2 2v8a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2V7z' fill='#FBBF24'/><path d='M3 9h18v8a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2V9z' fill='#F59E0B' opacity='.9'/></svg>"; }
static const char *svg_icon_drives(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><rect x='3' y='6' width='18' height='12' rx='2.5' fill='#64748B'/><rect x='5' y='8' width='14' height='8' rx='1.5' fill='#475569'/><circle cx='16.5' cy='12' r='1.2' fill='#34D399'/><rect x='7' y='11' width='5' height='2' rx='1' fill='#94A3B8'/></svg>"; }
static const char *svg_icon_settings(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><path fill='#A3B3C8' d='M10.4 2.5h3.2l.5 2.2c.5.2 1 .4 1.5.7l2-.9 2.3 2.3-.9 2c.3.5.5 1 .7 1.5l2.2.5v3.2l-2.2.5c-.2.5-.4 1-.7 1.5l.9 2-2.3 2.3-2-.9c-.5.3-1 .5-1.5.7l-.5 2.2h-3.2l-.5-2.2c-.5-.2-1-.4-1.5-.7l-2 .9-2.3-2.3.9-2c-.3-.5-.5-1-.7-1.5L2 13.6v-3.2l2.2-.5c.2-.5.4-1 .7-1.5l-.9-2L6.3 4l2 .9c.5-.3 1-.5 1.5-.7l.6-1.7z'/><circle cx='12' cy='12' r='3.2' fill='#1F2937'/></svg>"; }
static const char *svg_icon_cmd(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><rect x='3' y='4' width='18' height='16' rx='2.5' fill='#111827'/><rect x='3' y='4' width='18' height='16' rx='2.5' stroke='#4B5563' stroke-width='1.2'/><path d='M7 9l3 3-3 3' stroke='#34D399' stroke-width='1.8' stroke-linecap='round' stroke-linejoin='round'/><path d='M12 15h4' stroke='#A7F3D0' stroke-width='1.8' stroke-linecap='round'/></svg>"; }
static const char *svg_icon_google(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'><path fill='#4285F4' d='M21.6 12.23c0-.68-.06-1.36-.18-2.02H12v3.83h5.4a4.62 4.62 0 0 1-2 3.03v2.5h3.23c1.9-1.75 2.97-4.34 2.97-7.34z'/><path fill='#34A853' d='M12 22c2.7 0 4.97-.9 6.63-2.43l-3.23-2.5c-.9.6-2.05.96-3.4.96-2.62 0-4.84-1.77-5.63-4.15H3.03v2.58A9.996 9.996 0 0 0 12 22z'/><path fill='#FBBC05' d='M6.37 13.88A6 6 0 0 1 6.06 12c0-.65.11-1.28.31-1.88V7.54H3.03A9.996 9.996 0 0 0 2 12c0 1.61.39 3.14 1.03 4.46l3.34-2.58z'/><path fill='#EA4335' d='M12 5.96c1.47 0 2.79.51 3.83 1.5l2.87-2.87C16.96 2.99 14.69 2 12 2A9.996 9.996 0 0 0 3.03 7.54l3.34 2.58c.79-2.38 3.01-4.16 5.63-4.16z'/></svg>"; }
static const char *svg_icon_bing(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><path d='M6 3l4 1.8v11.7l5.2-3-2.6-1.2-1.6-4L18 10.8v4.7L10 20l-4-2.2V3z' fill='#008373'/></svg>"; }
static const char *svg_icon_duck(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><circle cx='12' cy='12' r='9' fill='#DE5833'/><path d='M14.8 8.2c-.8-.9-2-1.4-3.4-1.3-2.3.1-4 1.8-4.1 4.1-.1 2.6 1.8 4.7 4.6 4.7 1.2 0 2.2-.4 3-1' stroke='white' stroke-width='1.2' stroke-linecap='round'/><circle cx='10.2' cy='10.2' r='.8' fill='white'/><circle cx='13.5' cy='10.2' r='.8' fill='white'/><path d='M11 13c.7.6 1.6.6 2.3 0' stroke='white' stroke-width='1' stroke-linecap='round'/><path d='M16.2 12.1c.9.1 1.7.4 2.2.8-.7.2-1.7.1-2.6-.2' fill='#FFB652'/></svg>"; }
static const char *svg_icon_brave(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><circle cx='12' cy='12' r='9' fill='#FB542B'/><path d='M12 6l2.2.7 1.8-.7 1.5 1.6-1 3.9c-.2 1.6-.8 2.8-1.8 3.8L12 18l-2.7-2.7c-1-1-1.6-2.2-1.8-3.8l-1-3.9L8 6l1.8.7L12 6z' fill='#FFFFFF'/><path d='M12 8.2l1.2.9-.5 1.6h-1.4l-.5-1.6 1.2-.9z' fill='#FB542B'/></svg>"; }
static const char *svg_icon_refresh(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><path d='M20 12a8 8 0 1 1-2.34-5.66' stroke='#60A5FA' stroke-width='1.8' stroke-linecap='round'/><path d='M20 4v5h-5' stroke='#60A5FA' stroke-width='1.8' stroke-linecap='round' stroke-linejoin='round'/></svg>"; }
static const char *svg_icon_quit(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><path d='M12 3v9' stroke='#F87171' stroke-width='1.8' stroke-linecap='round'/><path d='M7.5 5.7a7 7 0 1 0 9 0' stroke='#FCA5A5' stroke-width='1.8' stroke-linecap='round'/></svg>"; }
static const char *svg_icon_pin(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><path d='M9 3h6l-1 2v5l2 2v2h-4v6l-1 1-1-1v-6H6v-2l2-2V5L9 3z' fill='#FBBF24'/><path d='M9 3h6l-1 2H10L9 3z' fill='#FDE68A'/></svg>"; }
static const char *svg_icon_lock(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><rect x='5' y='10' width='14' height='10' rx='2.2' fill='#A78BFA'/><path d='M8 10V7a4 4 0 1 1 8 0v3' stroke='#C4B5FD' stroke-width='1.8' stroke-linecap='round'/><circle cx='12' cy='15' r='1.2' fill='#F5F3FF'/></svg>"; }
static const char *svg_icon_web(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><circle cx='12' cy='12' r='8' stroke='#7DD3FC' stroke-width='1.6'/><path d='M4 12h16' stroke='#7DD3FC' stroke-width='1.2'/><path d='M12 4c2.5 2.2 4 4.9 4 8s-1.5 5.8-4 8c-2.5-2.2-4-4.9-4-8s1.5-5.8 4-8z' stroke='#7DD3FC' stroke-width='1.2'/></svg>"; }
static const char *svg_icon_youtube(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><rect x='2.5' y='6.5' width='19' height='11' rx='3.2' fill='#FF3B30'/><path d='M10 9l5 3-5 3V9z' fill='#FFFFFF'/></svg>"; }
static const char *svg_icon_github(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><circle cx='12' cy='12' r='9' fill='#E5E7EB'/><path d='M12 5.2a6.8 6.8 0 0 0-2.15 13.25c.34.06.47-.15.47-.33v-1.2c-1.9.41-2.3-.8-2.3-.8-.31-.79-.76-1-.76-1-.62-.43.05-.42.05-.42.68.05 1.04.7 1.04.7.61 1.05 1.6.75 1.99.57.06-.44.24-.75.44-.92-1.52-.17-3.12-.76-3.12-3.39 0-.75.27-1.36.7-1.84-.07-.17-.3-.87.07-1.82 0 0 .57-.18 1.87.7a6.5 6.5 0 0 1 3.4 0c1.3-.88 1.87-.7 1.87-.7.37.95.14 1.65.07 1.82.44.48.7 1.09.7 1.84 0 2.64-1.6 3.22-3.13 3.39.25.21.47.63.47 1.27v1.88c0 .18.12.39.47.33A6.8 6.8 0 0 0 12 5.2z' fill='#111827'/></svg>"; }
static const char *svg_icon_wiki(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><circle cx='12' cy='12' r='9' fill='#F3F4F6'/><path d='M7.2 8.2h2.1l1.2 5.3 1.7-5.3h1.2l1.7 5.3 1.2-5.3h2.1l-2.2 7.8h-1.6L13 11.2 11.4 16H9.8L7.2 8.2z' fill='#374151'/></svg>"; }
static const char *svg_icon_reddit(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><circle cx='12' cy='12' r='9' fill='#FF4500'/><circle cx='9.2' cy='12.4' r='1.1' fill='#fff'/><circle cx='14.8' cy='12.4' r='1.1' fill='#fff'/><path d='M8.5 14.2c.9 1 2.1 1.5 3.5 1.5s2.6-.5 3.5-1.5' stroke='#fff' stroke-width='1.1' stroke-linecap='round'/><circle cx='16.8' cy='8.2' r='1' fill='#fff'/><path d='M13.2 7.2l2.2-.5.5 2.1' stroke='#fff' stroke-width='1' stroke-linecap='round' stroke-linejoin='round'/></svg>"; }
static const char *svg_icon_maps(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none'><path d='M12 3c-3 0-5.5 2.4-5.5 5.5 0 4.2 5.5 9.5 5.5 9.5s5.5-5.3 5.5-9.5C17.5 5.4 15 3 12 3z' fill='#34A853'/><circle cx='12' cy='8.5' r='2.3' fill='#fff'/></svg>"; }
/* App icon, embedded so the tray/window/UI work without any assets folder.
   "V0" is drawn as paths because nanosvg does not render <text>. */
static const char *svg_icon_app(void){ return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 192 192' fill='none'>"
    "<defs><linearGradient id='g' gradientUnits='userSpaceOnUse' x1='0' y1='0' x2='192' y2='192'>"
    "<stop offset='0' stop-color='#6cb6ff'/><stop offset='0.55' stop-color='#a78bfa'/><stop offset='1' stop-color='#56d4dd'/>"
    "</linearGradient></defs>"
    "<rect width='192' height='192' rx='42' fill='#07080d'/>"
    "<rect x='10' y='10' width='172' height='172' rx='34' stroke='url(#g)' stroke-width='4'/>"
    "<path d='M54 68 L68 68 L79 108 L90 68 L104 68 L87 124 L71 124 Z' fill='url(#g)'/>"
    "<path fill-rule='evenodd' fill='url(#g)' d='M126 66 C139 66 147 78 147 95 C147 112 139 124 126 124 C113 124 105 112 105 95 C105 78 113 66 126 66 Z M126 78 C119 78 116 85 116 95 C116 105 119 112 126 112 C133 112 136 105 136 95 C136 85 133 78 126 78 Z'/>"
    "</svg>"; }

static int svg_icon_id_for_result(Result *r) {
    if (!r) return 0;
    if (wcscmp(r->kind,L"filter")==0 && (wcsstr(r->path,L"/apps") || wcsstr(r->name,L"Apps"))) return 1;
    if (wcscmp(r->kind,L"filter")==0 && (wcsstr(r->path,L"/files") || wcsstr(r->name,L"Files"))) return 2;
    if (wcscmp(r->kind,L"filter")==0 && (wcsstr(r->path,L"/folders") || wcsstr(r->name,L"Folders"))) return 3;
    if (wcscmp(r->kind,L"filter")==0 && (wcsstr(r->path,L"/drives") || wcsstr(r->name,L"Drives"))) return 4;
    if (wcscmp(r->kind,L"cmd")==0 && (wcsstr(r->path,L"v0id:settings") || wcsstr(r->name,L"Settings"))) return 5;
    if (wcscmp(r->kind,L"filter")==0 && (wcsstr(r->path,L"/cmd") || wcsstr(r->name,L"Command"))) return 6;
    if (wcscmp(r->kind,L"filter")==0 && wcsstr(r->path,L"/p")) return 14;
    if ((wcscmp(r->kind,L"filter")==0 || wcscmp(r->kind,L"web")==0) && (wcsstr(r->path,L"google.") || wcsstr(r->path,L"@google") || wcsstr(r->name,L"Google"))) return 7;
    if ((wcscmp(r->kind,L"filter")==0 || wcscmp(r->kind,L"web")==0) && (wcsstr(r->path,L"bing.") || wcsstr(r->path,L"@bing") || wcsstr(r->name,L"Bing"))) return 8;
    if ((wcscmp(r->kind,L"filter")==0 || wcscmp(r->kind,L"web")==0) && (wcsstr(r->path,L"duckduckgo") || wcsstr(r->path,L"@duck") || wcsstr(r->name,L"DuckDuckGo"))) return 9;
    if ((wcscmp(r->kind,L"filter")==0 || wcscmp(r->kind,L"web")==0) && (wcsstr(r->path,L"search.brave.com") || wcsstr(r->path,L"@brave") || wcsstr(r->name,L"Brave"))) return 13;
    if ((wcscmp(r->kind,L"filter")==0 || wcscmp(r->kind,L"web")==0) && (wcsstr(r->path,L"youtube.com") || wcsstr(r->path,L"/yt ") || wcsstr(r->path,L"@yt ") || wcsstr(r->name,L"YouTube"))) return 16;
    if ((wcscmp(r->kind,L"filter")==0 || wcscmp(r->kind,L"web")==0) && (wcsstr(r->path,L"github.com") || wcsstr(r->path,L"/gh ") || wcsstr(r->path,L"@gh ") || wcsstr(r->name,L"GitHub"))) return 17;
    if ((wcscmp(r->kind,L"filter")==0 || wcscmp(r->kind,L"web")==0) && (wcsstr(r->path,L"wikipedia.org") || wcsstr(r->path,L"/wiki ") || wcsstr(r->path,L"@wiki ") || wcsstr(r->name,L"Wikipedia"))) return 18;
    if ((wcscmp(r->kind,L"filter")==0 || wcscmp(r->kind,L"web")==0) && (wcsstr(r->path,L"reddit.com") || wcsstr(r->path,L"/reddit ") || wcsstr(r->path,L"@reddit ") || wcsstr(r->name,L"Reddit"))) return 19;
    if ((wcscmp(r->kind,L"filter")==0 || wcscmp(r->kind,L"web")==0) && (wcsstr(r->path,L"google.com/maps") || wcsstr(r->path,L"/maps ") || wcsstr(r->path,L"@maps ") || wcsstr(r->name,L"Maps"))) return 20;
    if (wcscmp(r->kind,L"cmd")==0 && wcsstr(r->path,L"v0id:refresh-index")) return 10;
    if (wcscmp(r->kind,L"cmd")==0 && wcsstr(r->path,L"v0id:quit")) return 11;
    if (wcscmp(r->kind,L"plugin")==0) return 6;
    if (wcscmp(r->kind,L"web")==0) return 15;
    return 0;
}
static const char *svg_for_id(int id) {
    switch(id){
        case 1: return svg_icon_apps();
        case 2: return svg_icon_files();
        case 3: return svg_icon_folders();
        case 4: return svg_icon_drives();
        case 5: return svg_icon_settings();
        case 6: return svg_icon_cmd();
        case 7: return svg_icon_google();
        case 8: return svg_icon_bing();
        case 9: return svg_icon_duck();
        case 10: return svg_icon_refresh();
        case 11: return svg_icon_quit();
        case 12: return svg_icon_pin();
        case 13: return svg_icon_brave();
        case 14: return svg_icon_lock();
        case 15: return svg_icon_web();
        case 16: return svg_icon_youtube();
        case 17: return svg_icon_github();
        case 18: return svg_icon_wiki();
        case 19: return svg_icon_reddit();
        case 20: return svg_icon_maps();
    case 21: return svg_icon_app();
        default: return NULL;
    }
}

static HBITMAP rasterize_svg_bitmap(const char *svg, int size, int *outW, int *outH) {
    if (!svg || size <= 0) return NULL;
    /* nanosvg mutates the input buffer while parsing, so parse a mutable copy. */
    size_t slen = strlen(svg);
    char *svgCopy = (char*)malloc(slen + 1);
    if (!svgCopy) return NULL;
    memcpy(svgCopy, svg, slen + 1);
    NSVGimage *img = nsvgParse(svgCopy, "px", 96.0f);
    free(svgCopy);
    if (!img) return NULL;
    float baseW = img->width > 0 ? img->width : (float)size;
    float baseH = img->height > 0 ? img->height : (float)size;
    float maxDim = baseW > baseH ? baseW : baseH;
    if (maxDim <= 0.0f) maxDim = (float)size;
    float scale = (float)size / maxDim;
    if (scale <= 0) scale = 1.0f;
    int w = (int)(baseW * scale + 0.5f); if (w < 1) w = size;
    int h = (int)(baseH * scale + 0.5f); if (h < 1) h = size;
    NSVGrasterizer *rast = nsvgCreateRasterizer();
    if (!rast) { nsvgDelete(img); return NULL; }
    unsigned char *rgba = (unsigned char*)malloc((size_t)w * (size_t)h * 4);
    if (!rgba) { nsvgDeleteRasterizer(rast); nsvgDelete(img); return NULL; }
    memset(rgba, 0, (size_t)w * (size_t)h * 4);
    nsvgRasterize(rast, img, 0, 0, scale, rgba, w, h, w * 4);
    BITMAPV5HEADER bi; ZeroMemory(&bi, sizeof(bi));
    bi.bV5Size = sizeof(bi);
    bi.bV5Width = w;
    bi.bV5Height = -h;
    bi.bV5Planes = 1;
    bi.bV5BitCount = 32;
    bi.bV5Compression = BI_BITFIELDS;
    bi.bV5RedMask   = 0x00FF0000;
    bi.bV5GreenMask = 0x0000FF00;
    bi.bV5BlueMask  = 0x000000FF;
    bi.bV5AlphaMask = 0xFF000000;
    void *bits = NULL;
    HDC screen = GetDC(NULL);
    HBITMAP dib = CreateDIBSection(screen, (BITMAPINFO*)&bi, DIB_RGB_COLORS, &bits, NULL, 0);
    ReleaseDC(NULL, screen);
    if (!dib || !bits) { if (dib) DeleteObject(dib); free(rgba); nsvgDeleteRasterizer(rast); nsvgDelete(img); return NULL; }
    unsigned char *dst = (unsigned char*)bits;
    for (int i=0;i<w*h;i++) {
        unsigned char rv = rgba[i*4+0], gv = rgba[i*4+1], bv = rgba[i*4+2], a = rgba[i*4+3];
        /* premultiply for AlphaBlend(AC_SRC_ALPHA) */
        dst[i*4+0] = (unsigned char)((bv * a) / 255);
        dst[i*4+1] = (unsigned char)((gv * a) / 255);
        dst[i*4+2] = (unsigned char)((rv * a) / 255);
        dst[i*4+3] = a;
    }
    free(rgba);
    nsvgDeleteRasterizer(rast);
    nsvgDelete(img);
    if (outW) *outW = w; if (outH) *outH = h;
    return dib;
}

static HICON svg_to_hicon(const char *svg, int size) {
    int w = 0, h = 0;
    HBITMAP bmp = rasterize_svg_bitmap(svg, size, &w, &h);
    if (!bmp || w <= 0 || h <= 0) { if (bmp) DeleteObject(bmp); return NULL; }
    BITMAP bm; ZeroMemory(&bm, sizeof(bm));
    if (!GetObject(bmp, sizeof(bm), &bm) || !bm.bmBits) { DeleteObject(bmp); return NULL; }
    int n = w * h;
    unsigned char *out = (unsigned char*)malloc((size_t)n * 4);
    if (!out) { DeleteObject(bmp); return NULL; }
    unsigned char *src = (unsigned char*)bm.bmBits;
    for (int i = 0; i < n; i++) {
        unsigned a = src[i*4+3];
        if (a == 0) { out[i*4]=out[i*4+1]=out[i*4+2]=out[i*4+3]=0; }
        else {
            /* rasterizer gives premultiplied alpha; icons want straight alpha */
            out[i*4+0] = (unsigned char)((src[i*4+0] * 255) / a);
            out[i*4+1] = (unsigned char)((src[i*4+1] * 255) / a);
            out[i*4+2] = (unsigned char)((src[i*4+2] * 255) / a);
            out[i*4+3] = (unsigned char)a;
        }
    }
    DeleteObject(bmp);
    HICON ic = icon_from_bgra(out, w, h);
    free(out);
    return ic;
}

static void draw_svg_icon_mem(HDC hdc, int x, int y, int size, const char *svg, BYTE alpha) {
    if (!svg || size <= 0) return;
    int w=0,h=0; HBITMAP bmp = rasterize_svg_bitmap(svg, size, &w, &h);
    if (!bmp) return;
    HDC mem = CreateCompatibleDC(hdc);
    HGDIOBJ old = SelectObject(mem, bmp);
    BLENDFUNCTION bf; bf.BlendOp=AC_SRC_OVER; bf.BlendFlags=0; bf.SourceConstantAlpha=alpha; bf.AlphaFormat=AC_SRC_ALPHA;
    AlphaBlend(hdc, x, y, w, h, mem, 0,0,w,h, bf);
    SelectObject(mem, old);
    DeleteDC(mem);
    DeleteObject(bmp);
}

static HBITMAP get_svg_icon_cached(int id, int size, int *outW, int *outH) {
    if (outW) *outW = 0; if (outH) *outH = 0;
    for (int i=0;i<g_svg_cache_count;i++) {
        if (g_svg_cache[i].id == id && g_svg_cache[i].size == size) {
            HBITMAP bmp = g_svg_cache[i].bmp;
            BITMAP bm; ZeroMemory(&bm, sizeof(bm));
            if (bmp && GetObject(bmp, sizeof(bm), &bm) > 0 && bm.bmBits != NULL) {
                if (outW) *outW = g_svg_cache[i].w;
                if (outH) *outH = g_svg_cache[i].h;
                return bmp;
            }
            /* stale/invalid bitmap: drop and regenerate */
            if (bmp) DeleteObject(bmp);
            g_svg_cache[i] = g_svg_cache[g_svg_cache_count-1];
            g_svg_cache_count--;
            i--;
        }
    }
    const char *svg = svg_for_id(id);
    if (!svg) return NULL;
    int w=0,h=0; HBITMAP bmp = rasterize_svg_bitmap(svg, size, &w, &h);
    if (!bmp) return NULL;
    if (g_svg_cache_count < 64) {
        g_svg_cache[g_svg_cache_count].id = id; g_svg_cache[g_svg_cache_count].size = size; g_svg_cache[g_svg_cache_count].bmp = bmp; g_svg_cache[g_svg_cache_count].w=w; g_svg_cache[g_svg_cache_count].h=h; g_svg_cache_count++;
    } else {
        /* cache full: evict oldest entry */
        if (g_svg_cache[0].bmp) DeleteObject(g_svg_cache[0].bmp);
        for (int k=1;k<g_svg_cache_count;k++) g_svg_cache[k-1]=g_svg_cache[k];
        g_svg_cache_count = 63;
        g_svg_cache[g_svg_cache_count].id = id; g_svg_cache[g_svg_cache_count].size = size; g_svg_cache[g_svg_cache_count].bmp = bmp; g_svg_cache[g_svg_cache_count].w=w; g_svg_cache[g_svg_cache_count].h=h; g_svg_cache_count++;
    }
    if(outW)*outW=w; if(outH)*outH=h; return bmp;
}

static void draw_svg_icon(HDC hdc, int x, int y, int size, int iconId, BYTE alpha) {
    if (iconId <= 0 || !hdc) return;
    int w=0,h=0; HBITMAP bmp = get_svg_icon_cached(iconId, size, &w, &h);
    if (!bmp || w<=0 || h<=0) {
        /* one retry: clear bad cache entry was already handled, try rerender */
        bmp = get_svg_icon_cached(iconId, size, &w, &h);
        if (!bmp || w<=0 || h<=0) return;
    }
    HDC mem = CreateCompatibleDC(hdc);
    if (!mem) return;
    HGDIOBJ old = SelectObject(mem, bmp);
    if (!old) { DeleteDC(mem); return; }
    BLENDFUNCTION bf; bf.BlendOp=AC_SRC_OVER; bf.BlendFlags=0; bf.SourceConstantAlpha=alpha; bf.AlphaFormat=AC_SRC_ALPHA;
    AlphaBlend(hdc, x, y, w, h, mem, 0,0,w,h, bf);
    SelectObject(mem, old);
    DeleteDC(mem);
}

static HFONT make_ui_font(void) {
    return CreateFontW(-dpi(19), 0,0,0, FW_NORMAL, FALSE,FALSE,FALSE, DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH|FF_DONTCARE, L"Segoe UI");
}

static int text_width(HDC hdc, const WCHAR *text, int len) {
    if (len <= 0) return 0;
    SIZE sz; GetTextExtentPoint32W(hdc, text, len, &sz); return sz.cx;
}

static int caret_index_from_x(int x_in_input) {
    /* x_in_input is relative to text start (including scroll) */
    HDC hdc = GetDC(g_hwnd);
    HFONT f = make_ui_font(); HGDIOBJ o = SelectObject(hdc, f);
    int best = 0; int bestDist = 1000000;
    for (int i=0;i<=g_input_len;i++) {
        int w = text_width(hdc, g_input, i);
        int dist = x_in_input - w; if (dist < 0) dist = -dist;
        if (dist < bestDist) { bestDist = dist; best = i; }
    }
    SelectObject(hdc, o); DeleteObject(f); ReleaseDC(g_hwnd, hdc);
    return best;
}

static void ensure_caret_visible(void) {
    HDC hdc = GetDC(g_hwnd);
    HFONT f = make_ui_font(); HGDIOBJ o = SelectObject(hdc, f);
    int caretX = text_width(hdc, g_input, g_caret);
    int textAreaW = g_win_w - dpi(60) - dpi(58);
    if (textAreaW < 20) textAreaW = 20;
    if (caretX - g_scroll_x > textAreaW - 4) g_scroll_x = caretX - textAreaW + 4;
    if (caretX - g_scroll_x < 0) g_scroll_x = caretX;
    if (g_scroll_x < 0) g_scroll_x = 0;
    /* don't scroll past end unnecessarily */
    int totalW = text_width(hdc, g_input, g_input_len);
    if (totalW - g_scroll_x < textAreaW && totalW > textAreaW) g_scroll_x = totalW - textAreaW;
    if (totalW <= textAreaW) g_scroll_x = 0;
    SelectObject(hdc, o); DeleteObject(f); ReleaseDC(g_hwnd, hdc);
}


static void str_lower_copy(WCHAR *dst, const WCHAR *src, int cap) {
    int i=0; for(; src[i] && i<cap-1; i++){ WCHAR c=src[i]; if(c>='A'&&c<='Z') c = (WCHAR)(c - 'A' + 'a'); dst[i]=c; } dst[i]=0;
}
static bool wcontainsi(const WCHAR *hay, const WCHAR *needle) {
    if (!needle || !needle[0]) return true;
    WCHAR h[MAX_PATH]; WCHAR n[256];
    str_lower_copy(h, hay, MAX_PATH); str_lower_copy(n, needle, 256);
    return wcsstr(h,n) != NULL;
}
static bool wstartswithi(const WCHAR *hay, const WCHAR *needle) {
    WCHAR h[MAX_PATH]; WCHAR n[256];
    str_lower_copy(h, hay, MAX_PATH); str_lower_copy(n, needle, 256);
    size_t ln = wcslen(n); if (ln==0) return true;
    return wcsncmp(h,n,ln)==0;
}

static void add_index_item(const WCHAR *name, const WCHAR *pathW, const WCHAR *kind, int score) {
    if (!g_index_build) return;
    if (g_index_build_count >= g_index_cap) {
        if (!index_storage_grow()) return;
    }
    if (!name || !pathW || !name[0] || !pathW[0]) return;
    Result *r = &g_index_build[g_index_build_count++]; ZeroMemory(r,sizeof(Result));
    lstrcpynW(r->name, name, MAX_PATH);
    lstrcpynW(r->path, pathW, MAX_PATH);
    lstrcpynW(r->kind, kind, 16);
    r->score = score;
    for(int i=0;i<MAX_PATH-1 && r->name[i];i++){ WCHAR c=r->name[i]; r->name_lc[i]=(c>='A'&&c<='Z')?(WCHAR)(c-'A'+'a'):c; }
}

static void index_dir(const WCHAR *dir, const WCHAR *kind, int depth, int maxDepth, int limitForThis) {
    if (!g_index_build || depth > maxDepth || g_index_build_count >= MAX_INDEX) return;    WCHAR pat[MAX_PATH]; wsprintfW(pat, L"%s\\*", dir);
    WIN32_FIND_DATAW fd; HANDLE h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    int added = 0;
    do {
        if (fd.cFileName[0]=='.') continue;
        WCHAR full[MAX_PATH]; wsprintfW(full, L"%s\\%s", dir, fd.cFileName);
        bool isDir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        if (isDir) {
            if (depth < maxDepth) index_dir(full, L"folder", depth+1, maxDepth, limitForThis);
            add_index_item(fd.cFileName, full, L"folder", 40);
            added++;
        } else {
            WCHAR *ext = wcsrchr(fd.cFileName, L'.');
            bool ok = false;
            if (ext) {
                WCHAR el[16]; str_lower_copy(el, ext, 16);
                if (wcscmp(el,L".exe")==0 || wcscmp(el,L".lnk")==0 || wcscmp(el,L".bat")==0 || wcscmp(el,L".cmd")==0 || wcscmp(el,L".txt")==0 || wcscmp(el,L".md")==0 || wcscmp(el,L".pdf")==0 || wcscmp(el,L".png")==0 || wcscmp(el,L".jpg")==0 || wcscmp(el,L".jpeg")==0 || wcscmp(el,L".mp4")==0 || wcscmp(el,L".mp3")==0 || wcscmp(el,L".docx")==0 || wcscmp(el,L".xlsx")==0 || wcscmp(el,L".pptx")==0 || wcscmp(el,L".zip")==0) ok=true;
            }
            if (!ok) continue;
            WCHAR name[MAX_PATH]; lstrcpynW(name, fd.cFileName, MAX_PATH);
            WCHAR *dot = wcsrchr(name, L'.'); if (dot) *dot = 0;
            const WCHAR *k = kind;
            if (ext) {
                WCHAR el[16]; str_lower_copy(el, ext, 16);
                if (wcscmp(el,L".exe")==0 || wcscmp(el,L".lnk")==0 || wcscmp(el,L".bat")==0 || wcscmp(el,L".cmd")==0) k=L"app";
                else k=L"file";
            }
            add_index_item(name, full, k, (k[0]=='a'?80:30));
            added++;
        }
        if (added >= limitForThis) break;
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

static void index_start_menu(void) {
    WCHAR p1[MAX_PATH]; WCHAR p2[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"ProgramData", p1, MAX_PATH);
    if (n>0 && n<MAX_PATH) { WCHAR d[MAX_PATH]; wsprintfW(d, L"%s\\Microsoft\\Windows\\Start Menu\\Programs", p1); index_dir(d, L"app", 0, 3, 400); }
    n = GetEnvironmentVariableW(L"APPDATA", p2, MAX_PATH);
    if (n>0 && n<MAX_PATH) { WCHAR d[MAX_PATH]; wsprintfW(d, L"%s\\Microsoft\\Windows\\Start Menu\\Programs", p2); index_dir(d, L"app", 0, 3, 400); }
}

static void index_partition_ranges(Result *buf, int count, int *ao,int *ac,int *fo,int *fc,int *doff,int *dc,int *droff,int *drc,int *oo,int *oc) {
    Result *tmp = (Result*)HeapAlloc(GetProcessHeap(), 0, sizeof(Result) * (count>0?count:1));
    if (!tmp) { *ao=0;*ac=count;*fo=count;*fc=0;*doff=count;*dc=0;*droff=count;*drc=0;*oo=count;*oc=0; return; }
    int n=0;
    *ao=n; for(int i=0;i<count;i++) if (wcscmp(buf[i].kind,L"app")==0) tmp[n++]=buf[i]; *ac=n-*ao;
    *fo=n; for(int i=0;i<count;i++) if (wcscmp(buf[i].kind,L"file")==0) tmp[n++]=buf[i]; *fc=n-*fo;
    *doff=n; for(int i=0;i<count;i++) if (wcscmp(buf[i].kind,L"folder")==0) tmp[n++]=buf[i]; *dc=n-*doff;
    *droff=n; for(int i=0;i<count;i++) if (wcscmp(buf[i].kind,L"drive")==0) tmp[n++]=buf[i]; *drc=n-*droff;
    *oo=n; for(int i=0;i<count;i++) { const WCHAR *k=buf[i].kind; if (wcscmp(k,L"app")&&wcscmp(k,L"file")&&wcscmp(k,L"folder")&&wcscmp(k,L"drive")) tmp[n++]=buf[i]; } *oc=n-*oo;
    for(int i=0;i<count;i++) buf[i]=tmp[i];
    HeapFree(GetProcessHeap(),0,tmp);
}

static void build_index(void) {
    index_storage_init();
    InterlockedExchange(&g_indexing, 1);
    Result *target = (g_index == g_index_a) ? g_index_b : g_index_a;
    g_index_build = target;
    g_index_build_count = 0;

    DWORD mask = GetLogicalDrives();
    for (int i=0;i<26;i++) {
        if (mask & (1u<<i)) {
            WCHAR root[8]; wsprintfW(root, L"%c:\\", (WCHAR)('A'+i));
            WCHAR name[16]; wsprintfW(name, L"Drive %c:", (WCHAR)('A'+i));
            add_index_item(name, root, L"drive", 50);
        }
    }
    WCHAR home[MAX_PATH]; DWORD n=GetEnvironmentVariableW(L"USERPROFILE", home, MAX_PATH);
    if (n>0 && n<MAX_PATH) {
        WCHAR d[MAX_PATH];
        wsprintfW(d, L"%s\\Desktop", home); index_dir(d, L"file", 0, 1, 120);
        wsprintfW(d, L"%s\\Documents", home); index_dir(d, L"file", 0, 1, 120);
        wsprintfW(d, L"%s\\Downloads", home); index_dir(d, L"file", 0, 1, 120);
        wsprintfW(d, L"%s\\Pictures", home); index_dir(d, L"file", 0, 1, 60);
        wsprintfW(d, L"%s\\Videos", home); index_dir(d, L"file", 0, 1, 60);
        wsprintfW(d, L"%s\\Music", home); index_dir(d, L"file", 0, 1, 60);
    }
    index_start_menu();

    int ao=0,ac=0,fo=0,fc=0,doff=0,dc=0,dro=0,drc=0,oo=0,oc=0;
    index_partition_ranges(target, g_index_build_count, &ao,&ac,&fo,&fc,&doff,&dc,&dro,&drc,&oo,&oc);

    if (g_index_cs_init) EnterCriticalSection(&g_index_cs);
    g_index = target;
    g_index_count = g_index_build_count;
    g_idx_apps_off=ao; g_idx_apps_cnt=ac;
    g_idx_files_off=fo; g_idx_files_cnt=fc;
    g_idx_folders_off=doff; g_idx_folders_cnt=dc;
    g_idx_drives_off=dro; g_idx_drives_cnt=drc;
    g_idx_other_off=oo; g_idx_other_cnt=oc;
    g_index_ready = true;
    g_last_index_ms = GetTickCount();
    if (g_index_cs_init) LeaveCriticalSection(&g_index_cs);
    index_cache_save();

    g_index_build = NULL;
    g_index_build_count = 0;
    InterlockedExchange(&g_indexing, 0);
}

static DWORD WINAPI index_thread(LPVOID lp) { (void)lp; build_index(); return 0; }
static void start_index_async(void) {
    if (InterlockedCompareExchange(&g_indexing, 0, 0) != 0) return;
    HANDLE t = CreateThread(NULL,0,index_thread,NULL,0,NULL);
    if(t) CloseHandle(t);
}

static DWORD WINAPI watch_thread(LPVOID lp) {
    (void)lp;
    WCHAR path[MAX_PATH]; path[0]=0;
    if (!GetEnvironmentVariableW(L"USERPROFILE", path, MAX_PATH)) return 0;
    HANDLE h = CreateFileW(path, FILE_LIST_DIRECTORY,
        FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    char buf[4096]; DWORD bytes=0;
    for (;;) {
        if (ReadDirectoryChangesW(h, buf, sizeof(buf), TRUE,
            FILE_NOTIFY_CHANGE_FILE_NAME|FILE_NOTIFY_CHANGE_DIR_NAME|FILE_NOTIFY_CHANGE_LAST_WRITE,
            &bytes, NULL, NULL)) {
            g_file_watch_dirty = true;
            g_file_watch_last = GetTickCount();
        } else {
            Sleep(1000);
        }
        Sleep(250);
    }
    // CloseHandle(h);
    // return 0;
}

static void start_file_watcher(void) {
    HANDLE t = CreateThread(NULL,0,watch_thread,NULL,0,NULL);
    if (t) CloseHandle(t);
}

/* forward decls */
static void toggle_settings(HWND hwnd);
static void hide_window(HWND hwnd);
static void render(void);
static void layout_window(HWND hwnd);
static void bump_caret(void);
static void ensure_caret_visible(void);
static void run_search(void);
static void settings_layout(int *rowY, int *rowH, int *infoY, int *sx, int *sy, int *sw, int *btnX, int *btnY, int *btnW, int *btnH);
static void settings_tab_rects(RECT *rGeneral, RECT *rAppearance, RECT *rPerformance);
static int settings_accent_swatch_hit(int mx, int my);
static void get_accent_preset(int idx, int *r,int *g,int *b);

static void clear_results(void){ g_results_count=0; g_selected=0; g_hover_result=-1; g_hover_close=-1; g_remove_idx=-1; g_remove_anim=0; g_remove_phase=0; }

static int result_row_at(int y) {
    if (g_settings_open || g_results_count <= 0) return -1;
    int barH = g_slim_h;
    int rowH = dpi(44);
    float rel = ((float)(y - (barH + dpi(6))) / (float)rowH) + g_scroll_anim;
    int idx = (int)rel;
    if (rel < 0) idx = -1;
    if (idx < 0 || idx >= g_results_count) return -1;
    int ry = (int)((float)(barH + dpi(6)) + ((float)idx - g_scroll_anim) * (float)rowH);
    if (y < ry || y > ry + rowH) return -1;
    return idx;
}
static bool result_close_hit(int x, int y, int idx) {
    if (!g_showing_recents || idx < 0) return false;
    int barH = g_slim_h;
    int rowH = dpi(44);
    int ry = (int)((float)(barH + dpi(6)) + ((float)idx - g_scroll_anim) * (float)rowH);
    int cx = g_win_w - dpi(10) - dpi(28);
    int cy = ry + dpi(12);
    int cs = dpi(18);
    return (x >= cx && x <= cx+cs && y >= cy && y <= cy+cs);
}
static bool result_is_actionable_for_ctx(Result *r) {
    if (!r) return false;
    return !(wcscmp(r->kind,L"cmd")==0 || wcscmp(r->kind,L"filter")==0 || wcscmp(r->kind,L"web")==0 || wcscmp(r->kind,L"term")==0 || wcscmp(r->kind,L"msg")==0);
}

static void add_result(const WCHAR *name, const WCHAR *pathW, const WCHAR *kind, int score) {
    if (g_results_count >= MAX_RESULTS) return;
    /* dedupe by path */
    for(int i=0;i<g_results_count;i++){ if(lstrcmpiW(g_results[i].path,pathW)==0) return; }
    Result *r=&g_results[g_results_count++]; ZeroMemory(r,sizeof(Result));
    lstrcpynW(r->name,name,MAX_PATH); lstrcpynW(r->path,pathW,MAX_PATH); lstrcpynW(r->kind,kind,16); r->score=score;
    for(int i=0;i<MAX_PATH-1 && r->name[i];i++){ WCHAR c=r->name[i]; r->name_lc[i]=(c>='A'&&c<='Z')?(WCHAR)(c-'A'+'a'):c; }
}

static int result_cmp(const void *a,const void *b){ const Result *ra=a,*rb=b; return rb->score - ra->score; }

static void push_special(const WCHAR *q) {
    if (wcontainsi(L"settings", q) || wcontainsi(q, L"settings")) add_result(L"v0id Settings", L"v0id:settings", L"cmd", 200);
    if (wcontainsi(L"refresh index", q) || wcontainsi(q, L"refresh")) add_result(L"Refresh Index", L"v0id:refresh-index", L"cmd", 180);
    if (wcontainsi(L"quit exit", q) && (wcontainsi(L"quit",q)||wcontainsi(L"exit",q))) add_result(L"Quit v0idrun", L"v0id:quit", L"cmd", 170);
    if (wcontainsi(L"show desktop", q) || (wstartswithi(q,L"desktop") && wcslen(q)>=3)) add_result(L"Show Desktop", L"v0id:show-desktop", L"cmd", 160);
    if (wcontainsi(L"lock workstation pc", q) || wstartswithi(q,L"lock")) add_result(L"Lock PC", L"v0id:lock", L"cmd", 155);
    if (wcontainsi(L"sleep", q) || wstartswithi(q,L"sleep")) add_result(L"Sleep", L"v0id:sleep", L"cmd", 150);
    if (wcontainsi(L"shutdown power off", q) || wstartswithi(q,L"shutdown")) add_result(L"Shutdown", L"v0id:shutdown", L"cmd", 145);
    if (wcontainsi(L"restart reboot", q) || wstartswithi(q,L"restart") || wstartswithi(q,L"reboot")) add_result(L"Restart", L"v0id:restart", L"cmd", 144);
    if (wcontainsi(L"task manager taskmgr", q) || wstartswithi(q,L"task")) add_result(L"Task Manager", L"v0id:taskmgr", L"cmd", 140);
    if (wcontainsi(L"mute volume", q) || wstartswithi(q,L"mute")) add_result(L"Mute/Unmute Volume", L"v0id:mute", L"cmd", 138);
    if (wcontainsi(L"volume up", q)) add_result(L"Volume Up", L"v0id:volup", L"cmd", 137);
    if (wcontainsi(L"volume down", q)) add_result(L"Volume Down", L"v0id:voldown", L"cmd", 136);
    if (wcontainsi(L"media play pause", q) || wstartswithi(q,L"play") || wstartswithi(q,L"pause")) add_result(L"Play/Pause Media", L"v0id:playpause", L"cmd", 135);
    if (wcontainsi(L"next track", q)) add_result(L"Next Track", L"v0id:nexttrack", L"cmd", 134);
    if (wcontainsi(L"previous track", q) || wcontainsi(L"prev track", q)) add_result(L"Previous Track", L"v0id:prevtrack", L"cmd", 133);
    if (wcontainsi(L"task view", q) || wcontainsi(L"win tab", q) || wcontainsi(L"switch windows", q)) add_result(L"Task View", L"v0id:taskview", L"cmd", 132);
    if (wcontainsi(L"snap left", q)) add_result(L"Snap Window Left", L"v0id:snapleft", L"cmd", 131);
    if (wcontainsi(L"snap right", q)) add_result(L"Snap Window Right", L"v0id:snapright", L"cmd", 130);
    if (wcontainsi(L"maximize window", q)) add_result(L"Maximize Window", L"v0id:maximize", L"cmd", 129);
    if (wcontainsi(L"minimize window", q)) add_result(L"Minimize Window", L"v0id:minimize", L"cmd", 128);
}

typedef struct { const WCHAR *p; bool ok; } CalcP;
static void calc_skip(CalcP *c){ while(*c->p==L' '||*c->p==L'\t') c->p++; }
static double calc_expr(CalcP *c);
static double calc_number(CalcP *c){
    calc_skip(c);
    double sign=1.0;
    if(*c->p==L'+'){c->p++;} else if(*c->p==L'-'){sign=-1.0;c->p++;}
    calc_skip(c);
    if(*c->p==L'('){ c->p++; double v=calc_expr(c); calc_skip(c); if(*c->p==L')') c->p++; else c->ok=false; return sign*v; }
    /* constants / functions */
    if ((*c->p>=L'a'&&*c->p<=L'z') || (*c->p>=L'A'&&*c->p<=L'Z')) {
        WCHAR ident[32]; int n=0;
        while(((*c->p>=L'a'&&*c->p<=L'z')||(*c->p>=L'A'&&*c->p<=L'Z')||(*c->p>=L'0'&&*c->p<=L'9')||*c->p==L'_') && n<31){ WCHAR ch=*c->p++; if(ch>='A'&&ch<='Z') ch=(WCHAR)(ch-'A'+'a'); ident[n++]=ch; }
        ident[n]=0;
        if (wcscmp(ident,L"pi")==0) return sign*3.14159265358979323846;
        if (wcscmp(ident,L"e")==0) return sign*2.71828182845904523536;
        calc_skip(c);
        if (*c->p=='(') {
            c->p++;
            double a = calc_expr(c);
            double b = 0; bool hasB=false;
            calc_skip(c);
            if (*c->p==L',') { c->p++; b = calc_expr(c); hasB=true; }
            calc_skip(c);
            if (*c->p==L')') c->p++; else c->ok=false;
            double r=0;
            double ang = a;
            if (g_cfg.calc_degrees && (wcscmp(ident,L"sin")==0||wcscmp(ident,L"cos")==0||wcscmp(ident,L"tan")==0)) ang = a * 3.14159265358979323846 / 180.0;
            if (wcscmp(ident,L"sqrt")==0) r = sqrt(a);
            else if (wcscmp(ident,L"abs")==0) r = fabs(a);
            else if (wcscmp(ident,L"sin")==0) r = sin(ang);
            else if (wcscmp(ident,L"cos")==0) r = cos(ang);
            else if (wcscmp(ident,L"tan")==0) r = tan(ang);
            else if (wcscmp(ident,L"ln")==0) r = log(a);
            else if (wcscmp(ident,L"log")==0) r = log10(a);
            else if (wcscmp(ident,L"pow")==0) { if(!hasB){c->ok=false; return 0;} r = pow(a,b); }
            else { c->ok=false; return 0; }
            return sign*r;
        }
        c->ok=false; return 0;
    }
    if(!(*c->p>=L'0'&&*c->p<=L'9') && *c->p!=L'.'){ c->ok=false; return 0; }
    double v=0; while(*c->p>=L'0'&&*c->p<=L'9'){ v=v*10+(*c->p-L'0'); c->p++; }
    if(*c->p==L'.'){ c->p++; double base=0.1; while(*c->p>=L'0'&&*c->p<=L'9'){ v+=(*c->p-L'0')*base; base*=0.1; c->p++; } }
    return sign*v;
}
static double calc_term(CalcP *c){
    double v=calc_number(c);
    for(;;){ calc_skip(c); WCHAR op=*c->p; if(op!=L'*'&&op!=L'/'&&op!=L'%') break; c->p++; double r=calc_number(c);
        if(op==L'*') v*=r; else if(op==L'/'){ if(r==0){c->ok=false; return 0;} v/=r; } else { if((long long)r==0){c->ok=false; return 0;} v=(double)((long long)v % (long long)r); }
    }
    return v;
}
static double calc_expr(CalcP *c){
    double v=calc_term(c);
    for(;;){ calc_skip(c); WCHAR op=*c->p; if(op!=L'+'&&op!=L'-') break; c->p++; double r=calc_term(c); if(op==L'+') v+=r; else v-=r; }
    return v;
}
static bool calc_try_eval(const WCHAR *q, double *out) {
    const WCHAR *p=q; while(*p==L' ') p++;
    bool hadEq = (*p==L'=');
    if(hadEq) p++;
    while(*p==L' ') p++;
    if(!*p) return false;
    bool hasDigit=false, hasOp=false;
    for(const WCHAR *t=p; *t; t++){
        if(*t>=L'0'&&*t<=L'9') hasDigit=true;
        else if(*t==L'+'||*t==L'-'||*t==L'*'||*t==L'/'||*t==L'%'||*t==L'('||*t==L')'||*t==L'.'||*t==L' '){ if(*t==L'+'||*t==L'*'||*t==L'/'||*t==L'%'||*t==L')') hasOp=true; }
        else return false;
    }
    /* allow "-3+4" or "=3" etc; require either '=' prefix or an operator and digit */
    if(!hasDigit) return false;
    if(!hadEq && !hasOp) {
        /* maybe "2+2" has '+' but we marked hasOp only for some; check manually */
        bool op2=false; for(const WCHAR *t=p; *t; t++){ if(*t==L'+'||*t==L'-'||*t==L'*'||*t==L'/'||*t==L'%') {op2=true; break;} }
        if(!op2) return false;
    }
    CalcP c; c.p=p; c.ok=true;
    double v = calc_expr(&c);
    calc_skip(&c);
    if(!c.ok || *c.p!=0) return false;
    *out=v; return true;
}
static void calc_format(double v, WCHAR *out, int cap){
    /* format nicely */
    long long iv = (long long)v;
    if ((double)iv == v) wsprintfW(out, L"%I64d", (long long)iv);
    else {
        char buf[64]; sprintf(buf, "%.10g", v);
        MultiByteToWideChar(CP_UTF8,0,buf,-1,out,cap);
    }
}

static bool is_web_query(const WCHAR *q) {
    return wstartswithi(q, L"http://") || wstartswithi(q, L"https://") || wstartswithi(q, L"www.");
}
static void build_web_search_url(const WCHAR *term, WCHAR *out, int cap) {
    switch(g_cfg.search_provider) {
        case 1: wsprintfW(out, L"https://duckduckgo.com/?q=%s", term); break;
        case 2: wsprintfW(out, L"https://www.bing.com/search?q=%s", term); break;
        case 3: wsprintfW(out, L"https://search.brave.com/search?q=%s", term); break;
        default: wsprintfW(out, L"https://www.google.com/search?q=%s", term); break;
    }
    (void)cap;
}
static const WCHAR *search_provider_name(void) {
    switch(g_cfg.search_provider) { case 1: return L"DuckDuckGo"; case 2: return L"Bing"; case 3: return L"Brave"; default: return L"Google"; }
}
static bool is_private_mode_active(void) {
    return g_cfg.private_mode || g_private_query;
}

static void open_path(const WCHAR *pathW) {
    ShellExecuteW(NULL, L"open", pathW, NULL, NULL, SW_SHOWNORMAL);
}

static bool get_default_browser_cmd(WCHAR *out, DWORD cap) {
    out[0]=0;
    HKEY k=NULL; DWORD sz;
    /* UserChoice ProgId */
    WCHAR progId[256]; progId[0]=0; sz = sizeof(progId);
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\Shell\\Associations\\UrlAssociations\\http\\UserChoice", 0, KEY_READ, &k) == ERROR_SUCCESS) {
        DWORD type=0; DWORD cb=sizeof(progId);
        if (RegQueryValueExW(k, L"ProgId", NULL, &type, (LPBYTE)progId, &cb) != ERROR_SUCCESS) progId[0]=0;
        RegCloseKey(k); k=NULL;
    }
    WCHAR key[512];
    if (progId[0]) {
        wsprintfW(key, L"%s\\shell\\open\\command", progId);
        if (RegOpenKeyExW(HKEY_CLASSES_ROOT, key, 0, KEY_READ, &k) == ERROR_SUCCESS) {
            DWORD type=0; DWORD cb=cap*sizeof(WCHAR);
            if (RegQueryValueExW(k, NULL, NULL, &type, (LPBYTE)out, &cb) != ERROR_SUCCESS) out[0]=0;
            RegCloseKey(k); k=NULL;
        }
    }
    if (!out[0]) {
        /* fallback: HTTP handler */
        if (RegOpenKeyExW(HKEY_CLASSES_ROOT, L"HTTP\\shell\\open\\command", 0, KEY_READ, &k) == ERROR_SUCCESS) {
            DWORD type=0; DWORD cb=cap*sizeof(WCHAR);
            if (RegQueryValueExW(k, NULL, NULL, &type, (LPBYTE)out, &cb) != ERROR_SUCCESS) out[0]=0;
            RegCloseKey(k); k=NULL;
        }
    }
    return out[0] != 0;
}

static void extract_exe_from_cmd(const WCHAR *cmd, WCHAR *exeOut, DWORD cap) {
    exeOut[0]=0;
    if (!cmd || !cmd[0]) return;
    const WCHAR *p = cmd;
    while (*p == L' ' || *p == L'\t' || *p == L'"') p++;
    /* if quoted, cmd started with quote */
    if (cmd[0] == L'"') {
        const WCHAR *q = wcschr(cmd+1, L'"');
        int n = q ? (int)(q - (cmd+1)) : lstrlenW(cmd+1);
        if (n >= (int)cap) n = (int)cap-1;
        for(int i=0;i<n;i++) exeOut[i]=cmd[1+i];
        exeOut[n]=0;
        return;
    }
    /* unquoted: take until space that looks like start of args */
    int i=0; while (p[i] && p[i] != L'"') {
        if (p[i] == L' ' ) {
            /* if rest contains :// or %1 treat as arg boundary */
            const WCHAR *rest = p+i+1;
            if (wcsstr(rest, L"%1") || wcsstr(rest, L"http") || wcsstr(rest, L"--")) break;
        }
        if (i < (int)cap-1) exeOut[i]=p[i];
        i++;
    }
    if (i >= (int)cap) i=(int)cap-1;
    exeOut[i]=0;
    /* trim trailing spaces */
    while (i>0 && (exeOut[i-1]==' '||exeOut[i-1]=='\t')) exeOut[--i]=0;
}

static bool exe_name_is(const WCHAR *exePath, const WCHAR *name) {
    const WCHAR *base = wcsrchr(exePath, L'\\');
    base = base ? base+1 : exePath;
    return lstrcmpiW(base, name) == 0;
}

static void open_url_private(const WCHAR *url) {
    WCHAR cmd[1024]; cmd[0]=0;
    WCHAR exe[MAX_PATH]; exe[0]=0;
    get_default_browser_cmd(cmd, 1024);
    extract_exe_from_cmd(cmd, exe, MAX_PATH);

    WCHAR args[1400]; args[0]=0;
    bool isFirefox = exe_name_is(exe, L"firefox.exe");
    bool isIE = exe_name_is(exe, L"iexplore.exe");
    bool isEdge = exe_name_is(exe, L"msedge.exe");
    /* default chromium-like: --incognito (chrome/brave/vivaldi/opera/chromium/whale/iron/etc) */
    if (exe[0] && GetFileAttributesW(exe) != INVALID_FILE_ATTRIBUTES) {
        if (isFirefox) wsprintfW(args, L"-private-window \"%s\"", url);
        else if (isIE) wsprintfW(args, L"-private \"%s\"", url);
        else if (isEdge) wsprintfW(args, L"--inprivate \"%s\"", url);
        else wsprintfW(args, L"--incognito \"%s\"", url);
        ShellExecuteW(NULL, L"open", exe, args, NULL, SW_SHOWNORMAL);
        return;
    }

    /* fallback: try common browser exes by name on PATH */
    const WCHAR *candidates[][2] = {
        {L"msedge.exe", L"--inprivate"},
        {L"chrome.exe", L"--incognito"},
        {L"brave.exe", L"--incognito"},
        {L"firefox.exe", L"-private-window"},
        {L"vivaldi.exe", L"--incognito"},
        {L"opera.exe", L"--incognito"},
        {L"chromium.exe", L"--incognito"},
    };
    for (int i=0;i<7;i++) {
        WCHAR found[MAX_PATH]; DWORD n = SearchPathW(NULL, candidates[i][0], NULL, MAX_PATH, found, NULL);
        if (n>0 && n<MAX_PATH) {
            wsprintfW(args, L"%s \"%s\"", candidates[i][1], url);
            ShellExecuteW(NULL, L"open", found, args, NULL, SW_SHOWNORMAL);
            return;
        }
    }
    /* last resort: open normally */
    ShellExecuteW(NULL, L"open", url, NULL, NULL, SW_SHOWNORMAL);
}
static void open_in_explorer(const WCHAR *pathW) {
    WCHAR args[MAX_PATH+8]; wsprintfW(args, L"/select,\"%s\"", pathW);
    ShellExecuteW(NULL, L"open", L"explorer.exe", args, NULL, SW_SHOWNORMAL);
}
static void run_cmdline(const WCHAR *cmd) {
    WCHAR c[1024]; lstrcpynW(c, cmd, 1024);
    STARTUPINFOW si; PROCESS_INFORMATION pi; ZeroMemory(&si,sizeof(si)); si.cb=sizeof(si); ZeroMemory(&pi,sizeof(pi));
    if (CreateProcessW(NULL, c, NULL,NULL,FALSE,0,NULL,NULL,&si,&pi)) { CloseHandle(pi.hThread); CloseHandle(pi.hProcess); }
}

static void execute_result(HWND hwnd, Result *r) {
    if (!r) return;
    if (wcscmp(r->kind, L"msg")==0) return;
    if (wcscmp(r->kind, L"filter")==0) {
        /* insert filter into input */
        lstrcpynW(g_input, r->path, 1024);
        g_input_len = lstrlenW(g_input);
        g_caret = g_input_len;
        g_sel_anchor = -1;
        run_search();
        layout_window(hwnd);
        g_input_focused = true;
        bump_caret();
        render();
        return;
    }
    if (wcscmp(r->kind, L"plugin")==0) {
        int idx = -1;
        if (wcsncmp(r->path, L"v0id:plugin:", 12)==0) idx = _wtoi(r->path + 12);
        if (idx >= 0 && idx < g_plugin_count) {
            run_plugin_command(hwnd, &g_plugins[idx]);
            recents_add(g_plugins[idx].name, r->path, L"plugin");
            hide_window(hwnd);
        }
        return;
    }
    if (wcscmp(r->kind, L"cmd")==0) {
        if (wcscmp(r->path, L"v0id:settings")==0) { if(!g_settings_open) toggle_settings(hwnd); return; }
        if (wcscmp(r->path, L"v0id:refresh-index")==0) { load_plugins(); start_index_async(); run_search(); render(); return; }
        if (wcscmp(r->path, L"v0id:quit")==0) { DestroyWindow(hwnd); return; }
        if (wcscmp(r->path, L"v0id:show-desktop")==0) { keybd_event(VK_LWIN,0,0,0); keybd_event('D',0,0,0); keybd_event('D',0,KEYEVENTF_KEYUP,0); keybd_event(VK_LWIN,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:lock")==0) { 
            typedef BOOL (WINAPI *PFN_LockWorkStation)(void);
            HMODULE u = GetModuleHandleW(L"user32.dll");
            PFN_LockWorkStation p = u ? (PFN_LockWorkStation)GetProcAddress(u, "LockWorkStation") : NULL;
            if (p) p(); hide_window(hwnd); return; 
        }
        if (wcscmp(r->path, L"v0id:sleep")==0) { 
            HMODULE pp = LoadLibraryW(L"powrprof.dll");
            typedef BOOLEAN (WINAPI *PFN_SetSuspendState)(BOOLEAN,BOOLEAN,BOOLEAN);
            if (pp) { PFN_SetSuspendState p = (PFN_SetSuspendState)GetProcAddress(pp, "SetSuspendState"); if (p) p(FALSE,FALSE,FALSE); }
            hide_window(hwnd); return; 
        }
        if (wcscmp(r->path, L"v0id:shutdown")==0) { ShellExecuteW(NULL,L"open",L"shutdown.exe",L"/s /t 0",NULL,SW_HIDE); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:restart")==0) { ShellExecuteW(NULL,L"open",L"shutdown.exe",L"/r /t 0",NULL,SW_HIDE); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:taskmgr")==0) { ShellExecuteW(NULL,L"open",L"taskmgr.exe",NULL,NULL,SW_SHOWNORMAL); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:mute")==0) { keybd_event(VK_VOLUME_MUTE,0,0,0); keybd_event(VK_VOLUME_MUTE,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:volup")==0) { keybd_event(VK_VOLUME_UP,0,0,0); keybd_event(VK_VOLUME_UP,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:voldown")==0) { keybd_event(VK_VOLUME_DOWN,0,0,0); keybd_event(VK_VOLUME_DOWN,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:playpause")==0) { keybd_event(VK_MEDIA_PLAY_PAUSE,0,0,0); keybd_event(VK_MEDIA_PLAY_PAUSE,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:nexttrack")==0) { keybd_event(VK_MEDIA_NEXT_TRACK,0,0,0); keybd_event(VK_MEDIA_NEXT_TRACK,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:prevtrack")==0) { keybd_event(VK_MEDIA_PREV_TRACK,0,0,0); keybd_event(VK_MEDIA_PREV_TRACK,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:taskview")==0) { keybd_event(VK_LWIN,0,0,0); keybd_event(VK_TAB,0,0,0); keybd_event(VK_TAB,0,KEYEVENTF_KEYUP,0); keybd_event(VK_LWIN,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:snapleft")==0) { keybd_event(VK_LWIN,0,0,0); keybd_event(VK_LEFT,0,0,0); keybd_event(VK_LEFT,0,KEYEVENTF_KEYUP,0); keybd_event(VK_LWIN,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:snapright")==0) { keybd_event(VK_LWIN,0,0,0); keybd_event(VK_RIGHT,0,0,0); keybd_event(VK_RIGHT,0,KEYEVENTF_KEYUP,0); keybd_event(VK_LWIN,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:maximize")==0) { keybd_event(VK_LWIN,0,0,0); keybd_event(VK_UP,0,0,0); keybd_event(VK_UP,0,KEYEVENTF_KEYUP,0); keybd_event(VK_LWIN,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:minimize")==0) { keybd_event(VK_LWIN,0,0,0); keybd_event(VK_DOWN,0,0,0); keybd_event(VK_DOWN,0,KEYEVENTF_KEYUP,0); keybd_event(VK_LWIN,0,KEYEVENTF_KEYUP,0); hide_window(hwnd); return; }
        if (wcscmp(r->path, L"v0id:clipboard")==0) {
            clear_results();
            for (int i=0;i<g_clip_count && g_results_count < MAX_RESULTS;i++) {
                WCHAR name[600]; lstrcpynW(name, g_clips[i], 600);
                add_result(name, g_clips[i], L"clip", 200-i);
            }
            if (g_results_count == 0) add_result(L"Clipboard is empty", L"", L"msg", 0);
            g_showing_recents = false; g_selected = 0; g_scroll_row=0; g_scroll_anim=0; g_scroll_target=0;
            layout_window(hwnd); render();
            return;
        }
    }
    if (wcscmp(r->kind, L"clip")==0 || wcscmp(r->kind, L"calc")==0) {
        /* copy to clipboard */
        if (OpenClipboard(hwnd)) {
            EmptyClipboard();
            size_t bytes = (lstrlenW(r->path)+1) * sizeof(WCHAR);
            HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, bytes);
            if (h) {
                void *p = GlobalLock(h);
                if (p) { memcpy(p, r->path, bytes); GlobalUnlock(h); SetClipboardData(CF_UNICODETEXT, h); }
                else GlobalFree(h);
            }
            CloseClipboard();
        }
        hide_window(hwnd);
        return;
    }
    bool priv = is_private_mode_active();
    if (wcscmp(r->kind, L"web")==0 || is_web_query(r->path)) {
        if (priv) open_url_private(r->path);
        else open_path(r->path);
    } else {
        open_path(r->path);
    }
    if (!priv) recents_add(r->name, r->path, r->kind);
    hide_window(hwnd);
}

static void fallback_scan_dir(const WCHAR *dir, const WCHAR *needle, int depth, int maxDepth, int *added) {
    if (depth > maxDepth || *added >= 20 || g_results_count >= MAX_RESULTS) return;
    WCHAR pat[MAX_PATH]; wsprintfW(pat, L"%s\\*", dir);
    WIN32_FIND_DATAW fd; HANDLE h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (wcscmp(fd.cFileName,L".")==0 || wcscmp(fd.cFileName,L"..")==0) continue;
        WCHAR full[MAX_PATH];
        lstrcpynW(full, dir, MAX_PATH);
        int fl = lstrlenW(full);
        if (fl > 0 && full[fl-1] != L'\\') { full[fl] = L'\\'; full[fl+1]=0; }
        lstrcatW(full, fd.cFileName);
        bool isDir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        if (wcontainsi(fd.cFileName, needle)) {
            if (isDir) {
                add_result(fd.cFileName, full, L"folder", 120);
            } else {
                const WCHAR *ext = wcsrchr(fd.cFileName, L'.');
                WCHAR el[8]; el[0]=0;
                if (ext) { int ei=0; for(; ext[ei] && ei<7; ei++){ WCHAR c=ext[ei]; if(c>='A'&&c<='Z') c=(WCHAR)(c-'A'+'a'); el[ei]=c; } el[ei]=0; }
                bool isExec = (wcscmp(el,L".exe")==0 || wcscmp(el,L".lnk")==0 || wcscmp(el,L".bat")==0 || wcscmp(el,L".cmd")==0);
                if (isExec) {
                    /* strip ext for name */
                    WCHAR nm[MAX_PATH]; lstrcpynW(nm, fd.cFileName, MAX_PATH);
                    WCHAR *dot = wcsrchr(nm, L'.'); if (dot) *dot = 0;
                    add_result(nm[0]?nm:fd.cFileName, full, L"app", 140);
                } else {
                    add_result(fd.cFileName, full, L"file", 90);
                }
            }
            (*added)++;
            if (*added >= 20 || g_results_count >= MAX_RESULTS) { FindClose(h); return; }
        }
        if (isDir && depth < maxDepth) {
            WCHAR low[260]; int li=0; for(; fd.cFileName[li] && li<259; li++){ WCHAR c=fd.cFileName[li]; if(c>='A'&&c<='Z') c=(WCHAR)(c-'A'+'a'); low[li]=c; } low[li]=0;
            if (wcscmp(low,L"windows")==0 || wcscmp(low,L"node_modules")==0 || wcscmp(low,L".git")==0 || wcscmp(low,L"appdata")==0) continue;
            fallback_scan_dir(full, needle, depth+1, maxDepth, added);
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

static bool g_search_pending = false;
static void run_search(void);
static DWORD g_search_seq = 0;
static volatile LONG g_search_busy = 0;
static volatile LONG g_search_dirty = 0;
static DWORD g_search_req_seq = 0;
static WCHAR g_search_req_q[1024];
static bool g_search_req_show_recents = true;
static Result g_search_req_recents[MAX_RECENTS];
static int g_search_req_recents_count = 0;
static Result g_search_pending_results[MAX_RESULTS];
static int g_search_pending_count = 0;
static bool g_search_pending_showing_recents = false;
static DWORD g_search_pending_seq = 0;
static CRITICAL_SECTION g_search_cs;
static bool g_search_cs_init = false;

typedef struct { Result *items; int count; } ResBuf;
static void rb_clear(ResBuf *b){ b->count=0; }
static void rb_add(ResBuf *b, const WCHAR *name, const WCHAR *pathW, const WCHAR *kind, int score) {
    if (b->count >= MAX_RESULTS) return;
    for(int i=0;i<b->count;i++){ if(lstrcmpiW(b->items[i].path,pathW)==0) return; }
    Result *r=&b->items[b->count++]; ZeroMemory(r,sizeof(Result));
    lstrcpynW(r->name,name,MAX_PATH); lstrcpynW(r->path,pathW,MAX_PATH); lstrcpynW(r->kind,kind,16); r->score=score;
    for(int i=0;i<MAX_PATH-1 && r->name[i];i++){ WCHAR c=r->name[i]; r->name_lc[i]=(c>='A'&&c<='Z')?(WCHAR)(c-'A'+'a'):c; }
}
static void rb_push_special(ResBuf *b, const WCHAR *q) {
    if (wcontainsi(L"settings", q) || wcontainsi(q, L"settings")) rb_add(b, L"v0id Settings", L"v0id:settings", L"cmd", 200);
    if (wcontainsi(L"refresh index", q) || wcontainsi(q, L"refresh")) rb_add(b, L"Refresh Index", L"v0id:refresh-index", L"cmd", 180);
    if (wcontainsi(L"quit exit", q) && (wcontainsi(L"quit",q)||wcontainsi(L"exit",q))) rb_add(b, L"Quit v0idrun", L"v0id:quit", L"cmd", 170);
    if (wcontainsi(L"show desktop", q) || (wstartswithi(q,L"desktop") && wcslen(q)>=3)) rb_add(b, L"Show Desktop", L"v0id:show-desktop", L"cmd", 160);
    if (wcontainsi(L"lock workstation pc", q) || wstartswithi(q,L"lock")) rb_add(b, L"Lock PC", L"v0id:lock", L"cmd", 155);
    if (wcontainsi(L"sleep", q) || wstartswithi(q,L"sleep")) rb_add(b, L"Sleep", L"v0id:sleep", L"cmd", 150);
    if (wcontainsi(L"shutdown power off", q) || wstartswithi(q,L"shutdown")) rb_add(b, L"Shutdown", L"v0id:shutdown", L"cmd", 145);
    if (wcontainsi(L"restart reboot", q) || wstartswithi(q,L"restart") || wstartswithi(q,L"reboot")) rb_add(b, L"Restart", L"v0id:restart", L"cmd", 144);
    if (wcontainsi(L"task manager taskmgr", q) || wstartswithi(q,L"task")) rb_add(b, L"Task Manager", L"v0id:taskmgr", L"cmd", 140);
    if (wcontainsi(L"mute volume", q) || wstartswithi(q,L"mute")) rb_add(b, L"Mute/Unmute Volume", L"v0id:mute", L"cmd", 138);
    if (wcontainsi(L"volume up", q)) rb_add(b, L"Volume Up", L"v0id:volup", L"cmd", 137);
    if (wcontainsi(L"volume down", q)) rb_add(b, L"Volume Down", L"v0id:voldown", L"cmd", 136);
    if (wcontainsi(L"media play pause", q) || wstartswithi(q,L"play") || wstartswithi(q,L"pause")) rb_add(b, L"Play/Pause Media", L"v0id:playpause", L"cmd", 135);
    if (wcontainsi(L"next track", q)) rb_add(b, L"Next Track", L"v0id:nexttrack", L"cmd", 134);
    if (wcontainsi(L"previous track", q) || wcontainsi(L"prev track", q)) rb_add(b, L"Previous Track", L"v0id:prevtrack", L"cmd", 133);
    if (wcontainsi(L"task view", q) || wcontainsi(L"win tab", q) || wcontainsi(L"switch windows", q)) rb_add(b, L"Task View", L"v0id:taskview", L"cmd", 132);
    if (wcontainsi(L"snap left", q)) rb_add(b, L"Snap Window Left", L"v0id:snapleft", L"cmd", 131);
    if (wcontainsi(L"snap right", q)) rb_add(b, L"Snap Window Right", L"v0id:snapright", L"cmd", 130);
    if (wcontainsi(L"maximize window", q)) rb_add(b, L"Maximize Window", L"v0id:maximize", L"cmd", 129);
    if (wcontainsi(L"minimize window", q)) rb_add(b, L"Minimize Window", L"v0id:minimize", L"cmd", 128);
}
static void rb_fallback_scan_dir(ResBuf *b, const WCHAR *dir, const WCHAR *needle, int depth, int maxDepth, int *added) {
    if (depth > maxDepth || *added >= 20 || b->count >= MAX_RESULTS) return;
    WCHAR pat[MAX_PATH]; wsprintfW(pat, L"%s\\*", dir);
    WIN32_FIND_DATAW fd; HANDLE h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (wcscmp(fd.cFileName,L".")==0 || wcscmp(fd.cFileName,L"..")==0) continue;
        WCHAR full[MAX_PATH]; lstrcpynW(full, dir, MAX_PATH);
        int fl = lstrlenW(full); if (fl > 0 && full[fl-1] != L'\\') { full[fl] = L'\\'; full[fl+1]=0; }
        lstrcatW(full, fd.cFileName);
        bool isDir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        if (wcontainsi(fd.cFileName, needle)) {
            if (isDir) { rb_add(b, fd.cFileName, full, L"folder", 120); }
            else {
                const WCHAR *ext = wcsrchr(fd.cFileName, L'.'); WCHAR el[8]; el[0]=0;
                if (ext) { int ei=0; for(; ext[ei] && ei<7; ei++){ WCHAR c=ext[ei]; if(c>='A'&&c<='Z') c=(WCHAR)(c-'A'+'a'); el[ei]=c; } el[ei]=0; }
                bool isExec = (wcscmp(el,L".exe")==0 || wcscmp(el,L".lnk")==0 || wcscmp(el,L".bat")==0 || wcscmp(el,L".cmd")==0);
                if (isExec) { WCHAR nm[MAX_PATH]; lstrcpynW(nm, fd.cFileName, MAX_PATH); WCHAR *dot = wcsrchr(nm, L'.'); if (dot) *dot = 0; rb_add(b, nm[0]?nm:fd.cFileName, full, L"app", 140); }
                else { rb_add(b, fd.cFileName, full, L"file", 90); }
            }
            (*added)++; if (*added >= 20) { FindClose(h); return; }
        }
        if (isDir && depth < maxDepth) rb_fallback_scan_dir(b, full, needle, depth+1, maxDepth, added);
        if (*added >= 20) break;
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

static int fuzzy_score(const WCHAR *hay, const WCHAR *needle) {
    if (!hay || !needle || !*needle) return 0;
    WCHAR tokenBuf[256];
    lstrcpynW(tokenBuf, needle, 256);
    int total = 0;
    int tokCount = 0;
    WCHAR *pTok = tokenBuf;
    while (*pTok) {
        while (*pTok == L' ') pTok++;
        if (!*pTok) break;
        WCHAR tokLocal[64]; int ti=0;
        while (*pTok && *pTok != L' ' && ti < 63) tokLocal[ti++] = *pTok++;
        tokLocal[ti] = 0;
        if (ti == 0) continue;
        tokCount++;
        int score = 0;
        int first = -1;
        int consec = 0;
        const WCHAR *h = hay;
        const WCHAR *n = tokLocal;
        while (*h && *n) {
            WCHAR hc = *h; if (hc>='A'&&hc<='Z') hc=(WCHAR)(hc-'A'+'a');
            WCHAR nc = *n; if (nc>='A'&&nc<='Z') nc=(WCHAR)(nc-'A'+'a');
            if (hc == nc) {
                if (first < 0) first = (int)(h - hay);
                score += 10 + consec*6;
                bool boundary = (h == hay);
                if (!boundary) {
                    WCHAR prev = *(h-1);
                    if (prev==L' '||prev==L'_'||prev==L'-'||prev==L'.'||prev==L'\\'||prev==L'/'||prev==L'('||prev==L')'||prev==L'['||prev==L']') boundary = true;
                    if (*h >= L'A' && *h <= L'Z' && prev >= L'a' && prev <= L'z') boundary = true;
                    if (*h >= L'0' && *h <= L'9' && (prev < L'0' || prev > L'9')) boundary = true;
                }
                if (boundary) score += 10;
                consec++;
                n++;
            } else if (*(h+1) && *(n+1)) {
                /* Swapped adjacent characters (transposition): "ltauncher"
                   should match "TLauncher", "wrod" should match "Word". */
                WCHAR h1 = *(h+1); if (h1>='A'&&h1<='Z') h1=(WCHAR)(h1-'A'+'a');
                WCHAR n1 = *(n+1); if (n1>='A'&&n1<='Z') n1=(WCHAR)(n1-'A'+'a');
                if (h1 == nc && n1 == hc) {
                    if (first < 0) first = (int)(h - hay);
                    score += 8;
                    bool boundary = (h == hay);
                    if (!boundary) {
                        WCHAR prev = *(h-1);
                        if (prev==L' '||prev==L'_'||prev==L'-'||prev==L'.'||prev==L'\\'||prev==L'/'||prev==L'('||prev==L')'||prev==L'['||prev==L']') boundary = true;
                        if (*h >= L'A' && *h <= L'Z' && prev >= L'a' && prev <= L'z') boundary = true;
                    }
                    if (boundary) score += 8;
                    consec = 0;
                    h += 2; n += 2;
                    continue;
                }
                consec = 0;
            } else {
                consec = 0;
            }
            h++;
        }
        if (*n) return 0;
        score -= first;
        int hlen = lstrlenW(hay);
        if (hlen > 0) score += (30 - (hlen > 30 ? 30 : hlen));
        total += score;
    }
    if (tokCount == 0) return 0;
    return total / tokCount + (tokCount - 1) * 5;
}

/* --- folder sizes (optional, off by default) --------------------------- */
typedef struct { WCHAR path[512]; unsigned long long size; DWORD tick; } FolderSizeEntry;
static FolderSizeEntry g_fs_cache[64];
static int g_fs_cache_count = 0;
static int g_fs_cache_next = 0;

/* Bounded recursive walk so a giant folder cannot stall the search worker
   forever. Returns the sum of file sizes found. */
static unsigned long long folder_size_walk(const WCHAR *dir, int depth, int *budget) {
    if (depth > 12 || *budget <= 0) return 0;
    WCHAR pat[1024];
    lstrcpynW(pat, dir, 1000);
    int pl = lstrlenW(pat);
    if (pl > 0 && pat[pl-1] != L'\\') { pat[pl++] = L'\\'; pat[pl] = 0; }
    if (pl + 2 >= 1000) return 0;
    pat[pl++] = L'*'; pat[pl] = 0;

    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    unsigned long long total = 0;
    do {
        if (--(*budget) < 0) break;
        if (fd.cFileName[0] == L'.' &&
            (fd.cFileName[1] == 0 || (fd.cFileName[1] == L'.' && fd.cFileName[2] == 0))) continue;
        /* don't follow junctions/symlinks (loops + double counting) */
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) continue;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            WCHAR sub[1024];
            lstrcpynW(sub, dir, 1000);
            int sl = lstrlenW(sub);
            if (sl > 0 && sub[sl-1] != L'\\') { sub[sl++] = L'\\'; sub[sl] = 0; }
            if (sl + lstrlenW(fd.cFileName) + 1 < 1000) {
                lstrcpynW(sub + sl, fd.cFileName, 1000 - sl);
                total += folder_size_walk(sub, depth + 1, budget);
            }
        } else {
            total += ((unsigned long long)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return total;
}

static unsigned long long folder_size_cached(const WCHAR *path) {
    DWORD now = GetTickCount();
    for (int i = 0; i < g_fs_cache_count; i++) {
        if (lstrcmpiW(g_fs_cache[i].path, path) == 0) {
            if (now - g_fs_cache[i].tick < 30000) return g_fs_cache[i].size;
            int budget = 5000;
            g_fs_cache[i].size = folder_size_walk(path, 0, &budget);
            g_fs_cache[i].tick = now;
            return g_fs_cache[i].size;
        }
    }
    int budget = 5000;
    unsigned long long sz = folder_size_walk(path, 0, &budget);
    int slot;
    if (g_fs_cache_count < 64) slot = g_fs_cache_count++;
    else { slot = g_fs_cache_next; g_fs_cache_next = (g_fs_cache_next + 1) % 64; }
    lstrcpynW(g_fs_cache[slot].path, path, 512);
    g_fs_cache[slot].size = sz;
    g_fs_cache[slot].tick = now;
    return sz;
}

/* wsprintfW has no %f, so sizes are formatted with integer math. */
static void format_size_date(WCHAR *out, unsigned long long bytes, const SYSTEMTIME *st) {
    if (bytes >= 1024ULL*1024ULL) {
        unsigned long long tenths = (bytes * 10ULL) / (1024ULL*1024ULL);
        wsprintfW(out, L"%u.%u MB  |  %04d-%02d-%02d",
            (unsigned)(tenths/10ULL), (unsigned)(tenths%10ULL),
            st->wYear, st->wMonth, st->wDay);
    } else {
        unsigned kb = (unsigned)((bytes + 1023ULL) / 1024ULL);
        wsprintfW(out, L"%u KB  |  %04d-%02d-%02d",
            kb, st->wYear, st->wMonth, st->wDay);
    }
}

static void compute_search_to(ResBuf *b, const WCHAR *input, bool showRecentsCfg, const Result *recents, int recentsCount, bool *outShowingRecents) {
    rb_clear(b); *outShowingRecents = false;
    WCHAR q[1024]; lstrcpynW(q, input ? input : L"", 1024);
    while(q[0]==' ') memmove(q,q+1,sizeof(WCHAR)*(lstrlenW(q)));
    int qlen = lstrlenW(q);
    while(qlen>0 && q[qlen-1]==' ') { q[--qlen]=0; }

    if (qlen == 0) {
        *outShowingRecents = true;
        if (showRecentsCfg) {
            for (int i=0;i<recentsCount && b->count<MAX_RESULTS;i++) {
                rb_add(b, recents[i].name, recents[i].path, recents[i].kind, 100-i);
                if (b->count>0) b->items[b->count-1].pinned = recents[i].pinned;
            }
        }
        return;
    }

    WCHAR ql[256]; str_lower_copy(ql,q,256);
    if ((ql[0]==L'/' || ql[0]==L'@') && wcschr(ql,L' ')==NULL) {
        const WCHAR *filters[] = {L"/apps",L"/files",L"/folders",L"/drives",L"/settings",L"/cmd",L"/google",L"/bing",L"/duck",L"/brave",L"/yt",L"/gh",L"/wiki",L"/reddit",L"/maps",L"/p",L"/refresh",L"/quit"};
        const WCHAR *names[]   = {L"Apps",L"Files",L"Folders",L"Drives",L"Settings",L"Command",L"Google Search",L"Bing Search",L"DuckDuckGo",L"Brave Search",L"YouTube",L"GitHub",L"Wikipedia",L"Reddit",L"Maps",L"Private mode",L"Refresh Index",L"Quit"};
        const WCHAR *descs[]   = {L"Search installed apps",L"Search files only",L"Search folders only",L"Search drives",L"Open settings panel",L"Run a terminal command",L"Search on Google",L"Search on Bing",L"Search on DuckDuckGo",L"Search on Brave Search",L"Search on YouTube",L"Search on GitHub",L"Search on Wikipedia",L"Search on Reddit",L"Search on Google Maps",L"Private web search mode",L"Rebuild file index",L"Exit v0idrun"};
        const WCHAR *kinds[]   = {L"filter",L"filter",L"filter",L"filter",L"cmd",L"filter",L"filter",L"filter",L"filter",L"filter",L"filter",L"filter",L"filter",L"filter",L"filter",L"filter",L"cmd",L"cmd"};
        const WCHAR *paths[]   = {L"/apps ",L"/files ",L"/folders ",L"/drives ",L"v0id:settings",L"/cmd ",L"@google ",L"@bing ",L"@duck ",L"@brave ",L"@yt ",L"@gh ",L"@wiki ",L"@reddit ",L"@maps ",L"/p ",L"v0id:refresh-index",L"v0id:quit"};
        for (int i=0;i<18;i++) {
            if (wcslen(ql)<=1 || wcsstr(filters[i], ql) || wcsstr(ql, filters[i]+1)) {
                rb_add(b, names[i], paths[i], kinds[i], 300-i);
                if (b->count>0) lstrcpynW(b->items[b->count-1].desc, descs[i], 128);
            }
        }
        if (b->count > 0) return;
    }

    if (wcsncmp(ql,L"@google ",8)==0 || wcsncmp(ql,L"/google ",8)==0) { WCHAR term[512]; lstrcpynW(term,q+8,512); WCHAR url[700]; wsprintfW(url,L"https://www.google.com/search?q=%s",term); rb_add(b,L"Search Google",url,L"web",300); return; }
    if (wcsncmp(ql,L"@bing ",6)==0 || wcsncmp(ql,L"/bing ",6)==0) { WCHAR term[512]; lstrcpynW(term,q+6,512); WCHAR url[700]; wsprintfW(url,L"https://www.bing.com/search?q=%s",term); rb_add(b,L"Search Bing",url,L"web",300); return; }
    if (wcsncmp(ql,L"@duck ",6)==0 || wcsncmp(ql,L"/duck ",6)==0) { WCHAR term[512]; lstrcpynW(term,q+6,512); WCHAR url[700]; wsprintfW(url,L"https://duckduckgo.com/?q=%s",term); rb_add(b,L"Search DuckDuckGo",url,L"web",300); return; }
    if (wcsncmp(ql,L"@brave ",7)==0 || wcsncmp(ql,L"/brave ",7)==0) { WCHAR term[512]; lstrcpynW(term,q+7,512); WCHAR url[700]; wsprintfW(url,L"https://search.brave.com/search?q=%s",term); rb_add(b,L"Search Brave",url,L"web",300); return; }
    if (wcsncmp(ql,L"/yt ",4)==0 || wcsncmp(ql,L"@yt ",4)==0) { WCHAR term[512]; lstrcpynW(term,q+4,512); WCHAR url[700]; wsprintfW(url,L"https://www.youtube.com/results?search_query=%s",term); rb_add(b,L"Search YouTube",url,L"web",300); return; }
    if (wcsncmp(ql,L"/gh ",4)==0 || wcsncmp(ql,L"@gh ",4)==0) { WCHAR term[512]; lstrcpynW(term,q+4,512); WCHAR url[700]; wsprintfW(url,L"https://github.com/search?q=%s",term); rb_add(b,L"Search GitHub",url,L"web",300); return; }
    if (wcsncmp(ql,L"/wiki ",6)==0 || wcsncmp(ql,L"@wiki ",6)==0) { WCHAR term[512]; lstrcpynW(term,q+6,512); WCHAR url[700]; wsprintfW(url,L"https://en.wikipedia.org/w/index.php?search=%s",term); rb_add(b,L"Search Wikipedia",url,L"web",300); return; }
    if (wcsncmp(ql,L"/reddit ",8)==0 || wcsncmp(ql,L"@reddit ",8)==0) { WCHAR term[512]; lstrcpynW(term,q+8,512); WCHAR url[700]; wsprintfW(url,L"https://www.reddit.com/search/?q=%s",term); rb_add(b,L"Search Reddit",url,L"web",300); return; }
    if (wcsncmp(ql,L"/maps ",6)==0 || wcsncmp(ql,L"@maps ",6)==0) { WCHAR term[512]; lstrcpynW(term,q+6,512); WCHAR url[700]; wsprintfW(url,L"https://www.google.com/maps/search/%s",term); rb_add(b,L"Search Maps",url,L"web",300); return; }
    if (wcsncmp(ql,L"@cmd ",5)==0 || wcsncmp(ql,L"/cmd ",5)==0 || wcsncmp(ql,L"!cmd ",5)==0) {
        WCHAR cmd[900]; lstrcpynW(cmd,q+5,900); if (b->count < MAX_RESULTS) { Result *r=&b->items[b->count++]; ZeroMemory(r,sizeof(Result)); lstrcpynW(r->name,L"Run command",MAX_PATH); lstrcpynW(r->path,cmd,MAX_PATH); lstrcpynW(r->kind,L"term",16); r->score=300; } return; }
    if (wcscmp(ql,L"/settings")==0 || wcscmp(ql,L"@settings")==0) { rb_add(b,L"v0id Settings",L"v0id:settings",L"cmd",300); return; }
    /* unit conversions */
    if (g_cfg.conversions_enabled) {
        double inV=0; WCHAR fromU[32]={0}, toU[32]={0};
        /* parse: <num> <unit> to <unit>  OR <num><unit> to <unit> */
        WCHAR a[64]={0}, bunit[32]={0}, c[16]={0}, dunit[32]={0};
        int n = swscanf(q, L"%lf %31ls %15ls %31ls", &inV, bunit, c, dunit);
        if (n < 4) {
            /* try compact like 10km to mi */
            n = 0;
            const WCHAR *p=q; while(*p==L' ') p++;
            WCHAR *endp=NULL; inV=wcstod(p,&endp);
            if (endp && endp!=p) {
                const WCHAR *p2=endp; while(*p2==L' ') p2++;
                int bi=0; while(*p2 && *p2!=L' ' && bi<31){ bunit[bi++]=*p2++; } bunit[bi]=0;
                while(*p2==L' ') p2++;
                int ci=0; while(*p2 && *p2!=L' ' && ci<15){ c[ci++]=*p2++; } c[ci]=0;
                while(*p2==L' ') p2++;
                int di=0; while(*p2 && *p2!=L' ' && di<31){ dunit[di++]=*p2++; } dunit[di]=0;
                if (bunit[0] && c[0] && dunit[0]) n=4;
            }
        }
        if (n == 4 && (wcsicmp(c,L"to")==0 || wcsicmp(c,L"in")==0)) {
            /* normalize units */
            WCHAR fu[16]={0}, tu[16]={0};
            for(int i=0;bunit[i]&&i<15;i++) fu[i]=(WCHAR)tolower(bunit[i]);
            for(int i=0;dunit[i]&&i<15;i++) tu[i]=(WCHAR)tolower(dunit[i]);
            double outV=0; bool ok=false; const WCHAR *outUnit=L"";
            /* length */
            if ((wcscmp(fu,L"km")==0||wcscmp(fu,L"kilometer")==0||wcscmp(fu,L"kilometers")==0) && (wcscmp(tu,L"miles")==0||wcscmp(tu,L"mile")==0||wcscmp(tu,L"mi")==0)) { outV=inV*0.621371; outUnit=L"mi"; ok=true; }
            else if ((wcscmp(fu,L"miles")==0||wcscmp(fu,L"mile")==0||wcscmp(fu,L"mi")==0) && (wcscmp(tu,L"km")==0||wcscmp(tu,L"kilometers")==0)) { outV=inV*1.609344; outUnit=L"km"; ok=true; }
            else if ((wcscmp(fu,L"m")==0||wcscmp(fu,L"meter")==0||wcscmp(fu,L"meters")==0) && (wcscmp(tu,L"ft")==0||wcscmp(tu,L"feet")==0||wcscmp(tu,L"foot")==0)) { outV=inV*3.28084; outUnit=L"ft"; ok=true; }
            else if ((wcscmp(fu,L"ft")==0||wcscmp(fu,L"feet")==0||wcscmp(fu,L"foot")==0) && (wcscmp(tu,L"m")==0||wcscmp(tu,L"meters")==0)) { outV=inV*0.3048; outUnit=L"m"; ok=true; }
            else if ((wcscmp(fu,L"cm")==0) && (wcscmp(tu,L"in")==0||wcscmp(tu,L"inch")==0||wcscmp(tu,L"inches")==0)) { outV=inV/2.54; outUnit=L"in"; ok=true; }
            else if ((wcscmp(fu,L"in")==0||wcscmp(fu,L"inch")==0||wcscmp(fu,L"inches")==0) && (wcscmp(tu,L"cm")==0)) { outV=inV*2.54; outUnit=L"cm"; ok=true; }
            /* weight */
            else if ((wcscmp(fu,L"kg")==0||wcscmp(fu,L"kilogram")==0||wcscmp(fu,L"kilograms")==0) && (wcscmp(tu,L"lb")==0||wcscmp(tu,L"lbs")==0||wcscmp(tu,L"pounds")==0)) { outV=inV*2.2046226218; outUnit=L"lb"; ok=true; }
            else if ((wcscmp(fu,L"lb")==0||wcscmp(fu,L"lbs")==0||wcscmp(fu,L"pounds")==0) && (wcscmp(tu,L"kg")==0||wcscmp(tu,L"kilograms")==0)) { outV=inV*0.45359237; outUnit=L"kg"; ok=true; }
            else if ((wcscmp(fu,L"g")==0||wcscmp(fu,L"gram")==0||wcscmp(fu,L"grams")==0) && (wcscmp(tu,L"oz")==0||wcscmp(tu,L"ounce")==0||wcscmp(tu,L"ounces")==0)) { outV=inV/28.349523125; outUnit=L"oz"; ok=true; }
            else if ((wcscmp(fu,L"oz")==0||wcscmp(fu,L"ounce")==0||wcscmp(fu,L"ounces")==0) && (wcscmp(tu,L"g")==0||wcscmp(tu,L"grams")==0)) { outV=inV*28.349523125; outUnit=L"g"; ok=true; }
            /* temp */
            else if ((wcscmp(fu,L"c")==0||wcscmp(fu,L"celsius")==0) && (wcscmp(tu,L"f")==0||wcscmp(tu,L"fahrenheit")==0)) { outV=inV*9.0/5.0+32.0; outUnit=L"F"; ok=true; }
            else if ((wcscmp(fu,L"f")==0||wcscmp(fu,L"fahrenheit")==0) && (wcscmp(tu,L"c")==0||wcscmp(tu,L"celsius")==0)) { outV=(inV-32.0)*5.0/9.0; outUnit=L"C"; ok=true; }
            else if ((wcscmp(fu,L"c")==0||wcscmp(fu,L"celsius")==0) && (wcscmp(tu,L"k")==0||wcscmp(tu,L"kelvin")==0)) { outV=inV+273.15; outUnit=L"K"; ok=true; }
            else if ((wcscmp(fu,L"k")==0||wcscmp(fu,L"kelvin")==0) && (wcscmp(tu,L"c")==0||wcscmp(tu,L"celsius")==0)) { outV=inV-273.15; outUnit=L"C"; ok=true; }
            /* data */
            else if ((wcscmp(fu,L"gb")==0) && (wcscmp(tu,L"mb")==0)) { outV=inV*1024.0; outUnit=L"MB"; ok=true; }
            else if ((wcscmp(fu,L"mb")==0) && (wcscmp(tu,L"gb")==0)) { outV=inV/1024.0; outUnit=L"GB"; ok=true; }
            else if ((wcscmp(fu,L"gb")==0) && (wcscmp(tu,L"tb")==0)) { outV=inV/1024.0; outUnit=L"TB"; ok=true; }
            else if ((wcscmp(fu,L"tb")==0) && (wcscmp(tu,L"gb")==0)) { outV=inV*1024.0; outUnit=L"GB"; ok=true; }
            /* time */
            else if ((wcscmp(fu,L"hours")==0||wcscmp(fu,L"hour")==0||wcscmp(fu,L"hr")==0||wcscmp(fu,L"h")==0) && (wcscmp(tu,L"min")==0||wcscmp(tu,L"mins")==0||wcscmp(tu,L"minutes")==0)) { outV=inV*60.0; outUnit=L"min"; ok=true; }
            else if ((wcscmp(fu,L"min")==0||wcscmp(fu,L"mins")==0||wcscmp(fu,L"minute")==0||wcscmp(fu,L"minutes")==0) && (wcscmp(tu,L"sec")==0||wcscmp(tu,L"secs")==0||wcscmp(tu,L"second")==0||wcscmp(tu,L"seconds")==0||wcscmp(tu,L"s")==0)) { outV=inV*60.0; outUnit=L"sec"; ok=true; }
            /* currency (offline static or online fetched rates) */
            if (!ok) {
                if (g_cfg.currency_online) trigger_currency_fetch();
    load_plugins();
                double fromUsd = 0.0, toUsd = 0.0;
                const WCHAR *outC = NULL;
                struct { const WCHAR *name; const char *key; const WCHAR *label; } cmap[] = {
                    {L"usd","usd",L"USD"}, {L"dollar","usd",L"USD"}, {L"dollars","usd",L"USD"},
                    {L"eur","eur",L"EUR"}, {L"euro","eur",L"EUR"}, {L"euros","eur",L"EUR"},
                    {L"gbp","gbp",L"GBP"}, {L"pound","gbp",L"GBP"}, {L"pounds","gbp",L"GBP"},
                    {L"pen","pen",L"PEN"}, {L"sol","pen",L"PEN"}, {L"soles","pen",L"PEN"},
                    {L"mad","mad",L"MAD"}, {L"dirham","mad",L"MAD"}, {L"dirhams","mad",L"MAD"},
                    {L"jpy","jpy",L"JPY"}, {L"yen","jpy",L"JPY"},
                    {L"cad","cad",L"CAD"}, {L"aud","aud",L"AUD"}, {L"chf","chf",L"CHF"}
                };
                int nmap = (int)(sizeof(cmap)/sizeof(cmap[0]));
                const char *fromKey=NULL; const char *toKey=NULL;
                for(int i=0;i<nmap;i++){ if(wcscmp(fu,cmap[i].name)==0){ fromKey=cmap[i].key; break; } }
                for(int i=0;i<nmap;i++){ if(wcscmp(tu,cmap[i].name)==0){ toKey=cmap[i].key; outC=cmap[i].label; break; } }
                if (fromKey && toKey) {
                    for(int i=0;i<g_cur_rates_count;i++){ if(strcmp(fromKey,g_cur_rates[i].name)==0) fromUsd=g_cur_rates[i].usdPerUnit; }
                    for(int i=0;i<g_cur_rates_count;i++){ if(strcmp(toKey,g_cur_rates[i].name)==0) toUsd=g_cur_rates[i].usdPerUnit; }
                }
                if (fromUsd > 0.0 && toUsd > 0.0) { outV = inV * fromUsd / toUsd; outUnit = outC; ok=true; }
            }
            if (ok) {
                WCHAR valStr[128]; calc_format(outV, valStr, 128);
                WCHAR name[256]; wsprintfW(name, L"%s %s", valStr, outUnit);
                rb_add(b, name, name, L"calc", 500);
                if (b->count>0) {
                    if (g_cfg.currency_online)
                        lstrcpynW(b->items[b->count-1].desc, L"Conversion (online rates) - Enter to copy", 128);
                    else
                        lstrcpynW(b->items[b->count-1].desc, L"Conversion (offline rates) - Enter to copy", 128);
                }
                return;
            }
        }
    }
    /* calculator */
    if (g_cfg.calc_enabled) {
        double calcVal=0;
        if (calc_try_eval(q, &calcVal)) {
            WCHAR valStr[128]; calc_format(calcVal, valStr, 128);
            WCHAR name[256]; lstrcpynW(name, valStr, 256);
            rb_add(b, name, valStr, L"calc", 500);
            if (b->count>0) lstrcpynW(b->items[b->count-1].desc, L"Calculator result - press Enter to copy", 128);
            return;
        }
    }
    if (is_web_query(q)) { rb_add(b,q,q,L"web",300); return; }

    bool onlyApps=false, onlyFiles=false, onlyFolders=false, onlyDrives=false;
    WCHAR term[256]; term[0]=0;
    WCHAR tmp[1024]; lstrcpynW(tmp,q,1024);
    WCHAR *p = tmp;
    while (*p) {
        while (*p == L' ') p++; if (!*p) break;
        WCHAR *start = p; while (*p && *p != L' ') p++;
        WCHAR tokbuf[256]; int tlen = (int)(p - start); if (tlen > 255) tlen = 255;
        for(int i=0;i<tlen;i++) tokbuf[i]=start[i]; tokbuf[tlen]=0;
        WCHAR tl[64]; str_lower_copy(tl,tokbuf,64);
        if (wcscmp(tl,L"/apps")==0||wcscmp(tl,L"@apps")==0) onlyApps=true;
        else if (wcscmp(tl,L"/files")==0||wcscmp(tl,L"@files")==0) onlyFiles=true;
        else if (wcscmp(tl,L"/folders")==0||wcscmp(tl,L"@folders")==0) onlyFolders=true;
        else if (wcscmp(tl,L"/drives")==0||wcscmp(tl,L"@drives")==0) onlyDrives=true;
        else if (wcscmp(tl,L"/p")==0||wcscmp(tl,L"@p")==0) { }
        else { if (term[0]) lstrcatW(term,L" "); lstrcatW(term,tokbuf); }
    }
    const WCHAR *needle = term[0] ? term : q;
    WCHAR needle_lc[260]; str_lower_copy(needle_lc, needle, 260);
    rb_push_special(b, needle);

    /* snapshot index */
    Result *index = NULL; int indexCount = 0;
    int ao=0,ac=0,fo=0,fc=0,doff=0,dc=0,dro=0,drc=0,oo=0,oc=0;
    if (g_index_cs_init) EnterCriticalSection(&g_index_cs);
    index = g_index; indexCount = g_index_count;
    ao=g_idx_apps_off; ac=g_idx_apps_cnt; fo=g_idx_files_off; fc=g_idx_files_cnt; doff=g_idx_folders_off; dc=g_idx_folders_cnt; dro=g_idx_drives_off; drc=g_idx_drives_cnt; oo=g_idx_other_off; oc=g_idx_other_cnt;
    if (g_index_cs_init) LeaveCriticalSection(&g_index_cs);

    /* choose ranges by filter */
    int ranges[5][2]; int rcount=0;
    if (onlyApps) { ranges[rcount][0]=ao; ranges[rcount++][1]=ac; }
    else if (onlyFiles) { ranges[rcount][0]=fo; ranges[rcount++][1]=fc; }
    else if (onlyFolders) { ranges[rcount][0]=doff; ranges[rcount++][1]=dc; }
    else if (onlyDrives) { ranges[rcount][0]=dro; ranges[rcount++][1]=drc; }
    else { ranges[rcount][0]=ao; ranges[rcount++][1]=ac; ranges[rcount][0]=fo; ranges[rcount++][1]=fc; ranges[rcount][0]=doff; ranges[rcount++][1]=dc; ranges[rcount][0]=dro; ranges[rcount++][1]=drc; ranges[rcount][0]=oo; ranges[rcount++][1]=oc; }

    int bucketPasses = (g_cfg.optimize && g_cfg.opt_buckets && qlen > 0 && needle_lc[0]) ? 2 : 1;
    WCHAR bucketChar = needle_lc[0];
    for (int pass=0; pass<bucketPasses; pass++) {
    bool useBucket = (bucketPasses == 2 && pass == 0);
    for (int ri=0; ri<rcount; ri++) {
        int start = ranges[ri][0]; int cnt = ranges[ri][1];
        for (int j=0;j<cnt;j++) {
            int i = start + j; if (i < 0 || i >= indexCount) continue;
            Result *it = &index[i];
            const WCHAR *hay = it->name_lc[0] ? it->name_lc : it->name;
            if (useBucket) {
                WCHAR c0 = hay[0]; if (c0>='A'&&c0<='Z') c0=(WCHAR)(c0-'A'+'a');
                if (c0 != bucketChar) continue;
            }
            bool nameMatch = (wcsstr(hay, needle_lc) != NULL);
            bool pathMatch = false;
            if (!nameMatch) {
                bool pathLike = (wcschr(needle,L'\\')!=NULL || wcschr(needle,L'/')!=NULL || wcschr(needle,L':')!=NULL || wcschr(needle,L'.')!=NULL || wcschr(needle,L' ')!=NULL);
                if (pathLike) pathMatch = wcontainsi(it->path, needle);
            }
            int fuzzy = 0;
            if (!nameMatch && !pathMatch && g_cfg.fuzzy_search) {
                fuzzy = fuzzy_score(hay, needle_lc);
                if (fuzzy < 20) fuzzy = 0;
            }
            if (!nameMatch && !pathMatch && fuzzy == 0) continue;
            int score = it->score;
            bool prefix = (wcsncmp(hay, needle_lc, wcslen(needle_lc))==0);
            if (nameMatch) { if (prefix) score += 120; else score += 60; }
            else if (pathMatch) score += 10;
            else score += fuzzy / 4;
            if (lstrcmpiW(it->name, needle)==0) score += 200;
            score += recent_launch_boost(it->path);
            if (b->count < MAX_RESULTS) {
                rb_add(b, it->name, it->path, it->kind, score);
                if (b->count>0) lstrcpynW(b->items[b->count-1].name_lc, it->name_lc, MAX_PATH);
            } else {
                int minI = 0; for (int k=1;k<b->count;k++) if (b->items[k].score < b->items[minI].score) minI=k;
                if (score > b->items[minI].score) {
                    lstrcpynW(b->items[minI].name, it->name, MAX_PATH);
                    lstrcpynW(b->items[minI].name_lc, it->name_lc, MAX_PATH);
                    lstrcpynW(b->items[minI].path, it->path, MAX_PATH);
                    lstrcpynW(b->items[minI].kind, it->kind, 16);
                    b->items[minI].desc[0]=0; b->items[minI].score = score; b->items[minI].pinned=false; b->items[minI].enter_anim=100; b->items[minI].remove_anim=0; b->items[minI].removing=false;
                }
            }
        }
    }
    if (pass == 0 && b->count >= 5) break;
    }

    /* sort */
    for (int i=1;i<b->count;i++){ Result k=b->items[i]; int j=i-1; while(j>=0 && b->items[j].score < k.score){ b->items[j+1]=b->items[j]; j--; } b->items[j+1]=k; }

    /* plugins (JSON) */
    for (int i=0;i<g_plugin_count && b->count < MAX_RESULTS;i++) {
        const WCHAR *hay = g_plugins[i].name;
        bool nameMatch = wcontainsi(hay, needle);
        bool keyMatch = (!nameMatch && g_plugins[i].keyword[0] && wcontainsi(g_plugins[i].keyword, needle));
        bool descMatch = (!nameMatch && !keyMatch && g_plugins[i].desc[0] && wcontainsi(g_plugins[i].desc, needle));
        int fuzzy = 0;
        if (!nameMatch && !keyMatch && !descMatch && g_cfg.fuzzy_search) {
            fuzzy = fuzzy_score(hay, needle_lc);
            if (fuzzy < 20) fuzzy = 0;
        }
        if (!nameMatch && !keyMatch && !descMatch && fuzzy == 0) continue;
        int score = 160;
        if (nameMatch) score += 80;
        if (keyMatch) score += 70;
        if (descMatch) score += 20;
        if (fuzzy) score += fuzzy/4;
        WCHAR id[64]; wsprintfW(id, L"v0id:plugin:%d", i);
        rb_add(b, g_plugins[i].name, id, L"plugin", score);
        if (b->count>0) lstrcpynW(b->items[b->count-1].desc, g_plugins[i].desc, 128);
    }

    /* direct PATH/filename fallback */
    if (qlen > 0 && !wcschr(q, L' ')) {
        WCHAR found[MAX_PATH]; DWORD n = SearchPathW(NULL, q, L".exe", MAX_PATH, found, NULL);
        if (n > 0 && n < MAX_PATH) { bool exists=false; for(int i=0;i<b->count;i++) if(lstrcmpiW(b->items[i].path,found)==0){exists=true;break;} if(!exists) rb_add(b,q,found,L"app",500); }
        else { DWORD a = GetFileAttributesW(q); if (a != INVALID_FILE_ATTRIBUTES) { bool exists=false; for(int i=0;i<b->count;i++) if(lstrcmpiW(b->items[i].path,q)==0){exists=true;break;} if(!exists) rb_add(b,q,q,(a & FILE_ATTRIBUTE_DIRECTORY)?L"folder":L"file",500); } }
    }
    if (b->count < 5 && qlen >= 3 && q[0] != L'/' && q[0] != L'@') {
        int added = 0; WCHAR lad[MAX_PATH];
        if (GetEnvironmentVariableW(L"LOCALAPPDATA", lad, MAX_PATH)) {
            WCHAR wa[MAX_PATH]; wsprintfW(wa, L"%s\\Microsoft\\WindowsApps", lad); rb_fallback_scan_dir(b, wa, needle, 0, 2, &added);
            WCHAR progs[MAX_PATH]; wsprintfW(progs, L"%s\\Programs", lad); rb_fallback_scan_dir(b, progs, needle, 0, 3, &added);
            WCHAR ms[MAX_PATH]; wsprintfW(ms, L"%s\\Microsoft", lad); rb_fallback_scan_dir(b, ms, needle, 0, 2, &added);
        }
        WCHAR pf[MAX_PATH]; if (GetEnvironmentVariableW(L"ProgramFiles", pf, MAX_PATH)) rb_fallback_scan_dir(b, pf, needle, 0, 2, &added);
        WCHAR pf86[MAX_PATH]; if (GetEnvironmentVariableW(L"ProgramFiles(x86)", pf86, MAX_PATH)) rb_fallback_scan_dir(b, pf86, needle, 0, 2, &added);
        WCHAR up[MAX_PATH]; if (GetEnvironmentVariableW(L"USERPROFILE", up, MAX_PATH)) { WCHAR desk[MAX_PATH]; wsprintfW(desk, L"%s\\Desktop", up); rb_fallback_scan_dir(b, desk, needle, 0, 2, &added); }
        if (b->count < 3 && qlen >= 4) {
            WCHAR drives[256]; DWORD dlen = GetLogicalDriveStringsW(256, drives);
            for (WCHAR *d = drives; dlen > 0 && *d; d += lstrlenW(d)+1) { UINT dt = GetDriveTypeW(d); if (dt != DRIVE_FIXED) continue; rb_fallback_scan_dir(b, d, needle, 0, 1, &added); if (added >= 10) break; }
        }
    }
    if (qlen > 0 && !wstartswithi(q,L"/") && !wstartswithi(q,L"@") && !wstartswithi(q,L"!") && !is_web_query(q)) {
        /* add web search fallback */
        WCHAR url[900]; build_web_search_url(q, url, 900);
        WCHAR name[600]; wsprintfW(name, L"Search %s for \"%s\"", search_provider_name(), q);
        bool exists=false; for(int i=0;i<b->count;i++) if(wcscmp(b->items[i].kind,L"web")==0 && lstrcmpiW(b->items[i].path,url)==0){exists=true;break;}
        if (!exists && b->count < MAX_RESULTS) {
            int pos = b->count < 5 ? b->count : 5;
            if (pos > b->count) pos = b->count;
            if (b->count < MAX_RESULTS) {
                /* insert near top/middle */
                for (int j=b->count; j>pos; j--) b->items[j]=b->items[j-1];
                ZeroMemory(&b->items[pos], sizeof(Result));
                lstrcpynW(b->items[pos].name, name, MAX_PATH);
                lstrcpynW(b->items[pos].path, url, MAX_PATH);
                lstrcpynW(b->items[pos].kind, L"web", 16);
                b->items[pos].score = 50;
                b->items[pos].enter_anim = 100;
                b->count++;
            }
        }
    }
    /* file/folder details (top results) */
    for (int i=0;i<b->count && i<20;i++) {
        Result *r = &b->items[i];
        if (r->desc[0]) continue;
        if (wcscmp(r->kind,L"file")==0 || wcscmp(r->kind,L"app")==0 || wcscmp(r->kind,L"folder")==0) {
            WIN32_FILE_ATTRIBUTE_DATA fad;
            if (GetFileAttributesExW(r->path, GetFileExInfoStandard, &fad)) {
                SYSTEMTIME st; FILETIME lt;
                FileTimeToLocalFileTime(&fad.ftLastWriteTime, &lt);
                FileTimeToSystemTime(&lt, &st);
                if (fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                    if (g_cfg.folder_sizes) {
                        unsigned long long bytes = folder_size_cached(r->path);
                        format_size_date(r->desc, bytes, &st);
                    } else {
                        lstrcpynW(r->desc, r->path, 128);
                    }
                } else {
                    unsigned long long bytes = ((unsigned long long)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
                    format_size_date(r->desc, bytes, &st);
                }
            } else {
                /* maybe a shortcut target hint */
                lstrcpynW(r->desc, r->path, 128);
            }
        } else if (wcscmp(r->kind,L"cmd")==0) {
            /* keep */
        }
    }

    if (b->count == 0 && qlen > 0) { rb_add(b, L"No results found :P", L"Try a different query", L"msg", 0); }
    if (b->count > MAX_RESULTS) b->count = MAX_RESULTS;
}
/* icon queue globals moved up */
static void update_private_query_flag(void) {
    g_private_query = false;
    WCHAR tmp[1024]; lstrcpynW(tmp, g_input, 1024);
    WCHAR *p = tmp;
    while (*p) {
        while (*p==L' ') p++; if(!*p) break;
        WCHAR *start=p; while(*p && *p!=L' ') p++;
        WCHAR tok[64]; int n=(int)(p-start); if(n>63) n=63; for(int i=0;i<n;i++) tok[i]=start[i]; tok[n]=0;
        WCHAR tl[64]; str_lower_copy(tl,tok,64);
        if (wcscmp(tl,L"/p")==0 || wcscmp(tl,L"@p")==0) { g_private_query = true; return; }
    }
}

static void schedule_search(void) {
    update_private_query_flag();
    g_search_pending = true;
    if (g_hwnd) { KillTimer(g_hwnd, TIMER_SEARCH); SetTimer(g_hwnd, TIMER_SEARCH, 45, NULL); }
}

static void apply_search_results(Result *srcList, int srcCount, bool showingRecents) {
    /* save old for diff */
    Result oldRes[MAX_RESULTS]; int oldCount = g_results_count;
    for(int i=0;i<oldCount;i++) oldRes[i]=g_results[i];

    clear_results();
    g_scroll_row = 0;
    g_scroll_anim = 0.0f;
    g_scroll_target = 0.0f;
    g_list_anim = 0;
    g_showing_recents = showingRecents;
    for(int i=0;i<srcCount && i<MAX_RESULTS;i++) g_results[i]=srcList[i];
    g_results_count = srcCount;
    if (g_results_count == 0 && g_input_len > 0) {
        add_result(L"No results found :P", L"Try a different query", L"msg", 0);
    }
    if (g_results_count > MAX_RESULTS) g_results_count = MAX_RESULTS;
    if (g_selected >= g_results_count) g_selected = 0;
    g_scroll_row = 0; g_scroll_anim = 0.0f;

    /* diff: keep existing items stable, animate only new/removed */
    bool same = (oldCount == g_results_count);
    if (same) {
        for(int i=0;i<g_results_count;i++) {
            if (lstrcmpiW(oldRes[i].path, g_results[i].path)!=0 || wcscmp(oldRes[i].kind, g_results[i].kind)!=0) { same=false; break; }
        }
    }
    if (same) {
        /* preserve anim states */
        bool needAnim = false;
        for(int i=0;i<g_results_count;i++) {
            g_results[i].enter_anim = oldRes[i].enter_anim;
            g_results[i].remove_anim = oldRes[i].remove_anim;
            g_results[i].removing = oldRes[i].removing;
            if (!g_results[i].removing && g_results[i].enter_anim <= 0) g_results[i].enter_anim = 30;
            if (g_results[i].enter_anim < 100 || g_results[i].removing) needAnim = true;
        }
        g_list_anim = 100;
        g_scroll_anim = (float)g_scroll_row;
        if (needAnim && g_hwnd) SetTimer(g_hwnd, TIMER_LIST, 15, NULL);
        return;
    }

    /* mark survivors/new */
    Result merged[MAX_RESULTS]; int mcount=0;
    /* keep removing old items that were already removing (let timer finish) */
    for(int i=0;i<oldCount && mcount<MAX_RESULTS;i++) {
        if (oldRes[i].removing) {
            merged[mcount]=oldRes[i];
            mcount++;
        }
    }
    /* build new list in order, preserving anim state for existing */
    Result newList[MAX_RESULTS]; int ncount = g_results_count;
    for(int i=0;i<ncount;i++) newList[i]=g_results[i];

    /* rebuild g_results as: new items in order, plus removed survivors not in new */
    g_results_count = 0;
    for(int i=0;i<ncount && g_results_count<MAX_RESULTS;i++) {
        Result nr = newList[i];
        int found = -1;
        for(int j=0;j<oldCount;j++) { if (!oldRes[j].removing && lstrcmpiW(oldRes[j].path, nr.path)==0 && wcscmp(oldRes[j].kind,nr.kind)==0) { found=j; break; } }
        if (found >= 0) {
            nr.enter_anim = oldRes[found].enter_anim;
            nr.remove_anim = 0; nr.removing = false;
            if (nr.enter_anim < 100) nr.enter_anim = 100;
        } else {
            nr.enter_anim = 30; nr.remove_anim = 0; nr.removing = false; /* start visible, animate in */
        }
        g_results[g_results_count++] = nr;
    }
    /* add removed items (were in old visible list but not in new) so they can animate out */
    int overlap = 0;
    for(int i=0;i<oldCount;i++) {
        if (oldRes[i].removing) continue;
        for(int j=0;j<ncount;j++) { if (lstrcmpiW(oldRes[i].path,newList[j].path)==0 && wcscmp(oldRes[i].kind,newList[j].kind)==0) { overlap++; break; } }
    }
    bool animateRemovals = (overlap > 0); /* skip removal anim when switching to a totally different list */
    int insertOffset = 0;
    if (animateRemovals) {
        for(int i=0;i<oldCount && g_results_count<MAX_RESULTS;i++) {
            if (oldRes[i].removing) continue;
            bool stillThere = false;
            for(int j=0;j<ncount;j++) { if (lstrcmpiW(oldRes[i].path,newList[j].path)==0 && wcscmp(oldRes[i].kind,newList[j].kind)==0) { stillThere=true; break; } }
            if (!stillThere) {
                Result rr = oldRes[i];
                rr.removing = true;
                if (rr.remove_anim <= 0) rr.remove_anim = 1;
                rr.enter_anim = 100;
                /* insert near where it was */
                int pos = i + insertOffset; if (pos > g_results_count) pos = g_results_count;
                if (pos < 0) pos = 0;
                if (g_results_count < MAX_RESULTS) {
                    for(int k=g_results_count;k>pos;k--) g_results[k]=g_results[k-1];
                    g_results[pos]=rr;
                    g_results_count++;
                    insertOffset++;
                }
            }
        }
    }

    /* ensure visible items are not stuck invisible */
    for(int i=0;i<g_results_count;i++) {
        if (!g_results[i].removing && g_results[i].enter_anim <= 0) g_results[i].enter_anim = 30;
    }
    g_list_anim = 100;
    g_scroll_anim = (float)g_scroll_row;
    if (g_hwnd) { layout_window(g_hwnd); SetTimer(g_hwnd, TIMER_LIST, 15, NULL); }
}

static void run_search(void) {
    update_private_query_flag();
    /* sync path (used by direct UI actions). Invalidate in-flight worker results. */
    if (g_search_cs_init) EnterCriticalSection(&g_search_cs);
    g_search_req_seq = ++g_search_seq;
    g_search_pending_seq = g_search_seq;
    if (g_search_cs_init) LeaveCriticalSection(&g_search_cs);
    InterlockedExchange(&g_search_dirty, 0);
    Result buf[MAX_RESULTS]; int n=0; bool showing=false; ResBuf rb; rb.items=buf; rb.count=0;
    compute_search_to(&rb, g_input, g_cfg.show_recents, g_recents, g_recents_count, &showing);
    apply_search_results(rb.items, rb.count, showing);
}

static void search_do_pass(void) {
    InterlockedExchange(&g_search_dirty, 0);
    WCHAR q[1024]; bool showRecents=false; Result recSnap[MAX_RECENTS]; int recN=0; DWORD seq=0;
    if (g_search_cs_init) EnterCriticalSection(&g_search_cs);
    lstrcpynW(q, g_search_req_q, 1024); showRecents = g_search_req_show_recents; recN = g_search_req_recents_count; if (recN>MAX_RECENTS) recN=MAX_RECENTS;
    for(int i=0;i<recN;i++) recSnap[i]=g_search_req_recents[i];
    seq = g_search_req_seq;
    if (g_search_cs_init) LeaveCriticalSection(&g_search_cs);

    Result out[MAX_RESULTS]; ResBuf rb; rb.items=out; rb.count=0; bool showing=false;
    compute_search_to(&rb, q, showRecents, recSnap, recN, &showing);

    if (g_search_cs_init) EnterCriticalSection(&g_search_cs);
    /* only publish latest */
    if (seq >= g_search_pending_seq) {
        g_search_pending_count = rb.count; if (g_search_pending_count>MAX_RESULTS) g_search_pending_count=MAX_RESULTS;
        for(int i=0;i<g_search_pending_count;i++) g_search_pending_results[i]=rb.items[i];
        g_search_pending_showing_recents = showing;
        g_search_pending_seq = seq;
    }
    if (g_search_cs_init) LeaveCriticalSection(&g_search_cs);
    if (g_hwnd) PostMessageW(g_hwnd, WM_SEARCH_DONE, 0, 0);
}

static DWORD WINAPI search_thread(LPVOID lp) {
    (void)lp;
    do { search_do_pass(); } while (InterlockedCompareExchange(&g_search_dirty, 0, 0) != 0);
    InterlockedExchange(&g_search_busy, 0);
    /* if dirtied right as we exited */
    if (InterlockedCompareExchange(&g_search_dirty, 0, 0) != 0) {
        if (InterlockedCompareExchange(&g_search_busy, 1, 0) == 0) {
            HANDLE th = CreateThread(NULL,0,search_thread,NULL,0,NULL); if(th) CloseHandle(th); else InterlockedExchange(&g_search_busy,0);
        }
    }
    return 0;
}

static HANDLE g_search_event = NULL;
static volatile LONG g_search_worker_started = 0;
static DWORD WINAPI search_worker_persistent(LPVOID lp) {
    (void)lp;
    for (;;) {
        WaitForSingleObject(g_search_event, INFINITE);
        ResetEvent(g_search_event);
        do { search_do_pass(); } while (InterlockedCompareExchange(&g_search_dirty, 0, 0) != 0);
        InterlockedExchange(&g_search_busy, 0);
        if (InterlockedCompareExchange(&g_search_dirty, 0, 0) != 0) {
            if (InterlockedCompareExchange(&g_search_busy, 1, 0) == 0) SetEvent(g_search_event);
        }
    }
    return 0;
}

static void start_search_worker(void) {
    if (g_search_cs_init) EnterCriticalSection(&g_search_cs);
    lstrcpynW(g_search_req_q, g_input, 1024);
    g_search_req_show_recents = g_cfg.show_recents;
    g_search_req_recents_count = g_recents_count; if (g_search_req_recents_count>MAX_RECENTS) g_search_req_recents_count=MAX_RECENTS;
    for(int i=0;i<g_search_req_recents_count;i++) g_search_req_recents[i]=g_recents[i];
    g_search_req_seq = ++g_search_seq;
    if (g_search_cs_init) LeaveCriticalSection(&g_search_cs);

    InterlockedExchange(&g_search_dirty, 1);
    if (g_cfg.optimize && g_cfg.opt_worker) {
        if (!g_search_event) g_search_event = CreateEventW(NULL, FALSE, FALSE, NULL);
        if (g_search_event) {
            if (InterlockedCompareExchange(&g_search_worker_started, 1, 0) == 0) {
                HANDLE th = CreateThread(NULL,0,search_worker_persistent,NULL,0,NULL);
                if (th) CloseHandle(th); else InterlockedExchange(&g_search_worker_started, 0);
            }
            if (InterlockedCompareExchange(&g_search_busy, 1, 0) == 0) SetEvent(g_search_event);
            return;
        }
    }
    if (InterlockedCompareExchange(&g_search_busy, 1, 0) == 0) {
        HANDLE th = CreateThread(NULL,0,search_thread,NULL,0,NULL);
        if (th) CloseHandle(th); else InterlockedExchange(&g_search_busy,0);
    }
}

static void hotkey_to_string(UINT mod, UINT vk, WCHAR *out, int cap);
static void apply_hotkey(HWND hwnd);
static void load_icons_async(void);

/* --- cached GDI fonts (used only when Optimize > Cache GDI objects) ---- */
#define FONT_CACHE_MAX 24
static HFONT g_font_cache[FONT_CACHE_MAX];
static int g_font_cache_px[FONT_CACHE_MAX];
static int g_font_cache_w[FONT_CACHE_MAX];
static int g_font_cache_n = 0;

static HFONT ui_font(int px, int weight) {
    if (!g_cfg.optimize || !g_cfg.opt_gdi_cache)
        return CreateFontW(-px,0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
    for (int i=0;i<g_font_cache_n;i++)
        if (g_font_cache_px[i]==px && g_font_cache_w[i]==weight) return g_font_cache[i];
    HFONT f = CreateFontW(-px,0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
    if (f && g_font_cache_n < FONT_CACHE_MAX) {
        g_font_cache[g_font_cache_n] = f;
        g_font_cache_px[g_font_cache_n] = px;
        g_font_cache_w[g_font_cache_n] = weight;
        g_font_cache_n++;
    }
    return f;
}
static void ui_font_done(HFONT f) {
    if (f && !(g_cfg.optimize && g_cfg.opt_gdi_cache)) DeleteObject(f);
}

static void draw_ui(HDC hdc, int w, int h, int alpha) {
    (void)alpha;
    SetBkMode(hdc, TRANSPARENT);

    /* header row */
    int barH = g_slim_h;
    /* icon */
    {
        int isz = dpi(28); int ix = dpi(18);
        draw_svg_icon(hdc, ix, (barH-isz)/2, isz, 21, 255);
    }

    /* settings button */
    int gearCx = w - dpi(28);
    int gearCy = barH/2;
    COLORREF gearCol = g_settings_open ? RGB(180,210,255) : RGB(120,126,135);
    draw_settings_icon(hdc, gearCx, gearCy, dpi(18), gearCol);

    /* input text */
    int textLeft = dpi(60);
    int textRight = w - dpi(58);
    RECT rc; rc.left=textLeft; rc.top=0; rc.right=textRight; rc.bottom=barH;

    HFONT font = ui_font(dpi(19), FW_NORMAL);
    HGDIOBJ old = SelectObject(hdc, font);

    /* clip input area */
    HRGN clip = CreateRectRgn(textLeft-1, 0, textRight, barH);
    SelectClipRgn(hdc, clip);

    if (g_input_len == 0) {
        SetTextColor(hdc, RGB(140,145,152));
        DrawTextW(hdc, L"Search something...", -1, &rc, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_NOPREFIX);
        /* caret at start when focused */
        if (g_visible && g_input_focused && g_caret_on) {
            int cx = textLeft;
            int top = (barH - dpi(22))/2;
            HPEN pen = CreatePen(PS_SOLID, 1, RGB(200,200,200));
            HGDIOBJ op=SelectObject(hdc,pen);
            MoveToEx(hdc,cx,top,NULL); LineTo(hdc,cx,top+dpi(22));
            SelectObject(hdc,op); DeleteObject(pen);
        }
    } else {
        ensure_caret_visible();
        SIZE fullSz; GetTextExtentPoint32W(hdc, g_input, g_input_len, &fullSz);
        int textX = textLeft - g_scroll_x;
        int textY = (barH - fullSz.cy)/2;

        /* selection */
        if (has_sel()) {
            int a,b; sel_range(&a,&b);
            SIZE sa,sb; GetTextExtentPoint32W(hdc, g_input, a, &sa); GetTextExtentPoint32W(hdc, g_input, b, &sb);
            RECT selR; selR.left = textX + sa.cx; selR.right = textX + sb.cx; selR.top = textY; selR.bottom = textY + fullSz.cy;
            HBRUSH sbsh = CreateSolidBrush(RGB(g_cfg.accent_r/3,g_cfg.accent_g/3+20,g_cfg.accent_b/2+20));
            FillRect(hdc, &selR, sbsh);
            DeleteObject(sbsh);
        }

        SetTextColor(hdc, RGB(220,224,230));
        TextOutW(hdc, textX, textY, g_input, g_input_len);

        /* caret */
        if (g_visible && g_input_focused && g_caret_on) {
            SIZE caretSz; GetTextExtentPoint32W(hdc, g_input, g_caret, &caretSz);
            int cx = textX + caretSz.cx; if (cx < textLeft) cx = textLeft; if (cx > textRight-1) cx = textRight-1;
            int top = textY;
            HPEN pen = CreatePen(PS_SOLID, 1, RGB(210,210,210));
            HGDIOBJ op=SelectObject(hdc,pen);
            MoveToEx(hdc,cx,top,NULL); LineTo(hdc,cx,top+fullSz.cy);
            SelectObject(hdc,op); DeleteObject(pen);
        }
    }
    SelectClipRgn(hdc, NULL);
    DeleteObject(clip);

    SelectObject(hdc, old);
    ui_font_done(font);

    /* results list */
    if (h > barH + 10 && !g_settings_open && g_results_count > 0) {
        HPEN sep = CreatePen(PS_SOLID, 1, RGB(45,49,56));
        HGDIOBJ op2=SelectObject(hdc,sep);
        MoveToEx(hdc, dpi(1), barH, NULL); LineTo(hdc, w-dpi(1), barH);
        SelectObject(hdc,op2); DeleteObject(sep);

        if (g_results_count == 1 && wcscmp(g_results[0].kind, L"msg") == 0) {
            HFONT fmsg = ui_font(dpi(20), FW_SEMIBOLD);
            HFONT fsub = ui_font(dpi(13), FW_NORMAL);
            RECT rc1 = {0, barH + dpi(26), w, barH + dpi(58)};
            RECT rc2 = {0, barH + dpi(56), w, h - dpi(8)};
            HGDIOBJ ofm = SelectObject(hdc,fmsg); SetTextColor(hdc, RGB(210,214,220));
            DrawTextW(hdc, g_results[0].name, -1, &rc1, DT_CENTER|DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX);
            SelectObject(hdc, fsub); SetTextColor(hdc, RGB(130,136,146));
            DrawTextW(hdc, g_results[0].desc, -1, &rc2, DT_CENTER|DT_TOP|DT_NOPREFIX|DT_WORDBREAK);
            SelectObject(hdc, ofm); ui_font_done(fsub); ui_font_done(fmsg);
        } else {
        HFONT f = ui_font(dpi(15), FW_NORMAL);
        HFONT fsmall = ui_font(dpi(12), FW_NORMAL);
        HGDIOBJ of=SelectObject(hdc,f);
        int rowH = dpi(44);
        int maxRows = (h - barH - dpi(10)) / rowH;
        if (maxRows < 1) maxRows = 1;
        int maxScroll = g_results_count - maxRows; if (maxScroll < 0) maxScroll = 0;
        if (g_scroll_row > maxScroll) g_scroll_row = maxScroll;
        if (g_scroll_row < 0) g_scroll_row = 0;

        /* clip results area */
        HRGN rgn = CreateRectRgn(dpi(6), barH+1, w-dpi(6), h-dpi(6));
        SelectClipRgn(hdc, rgn);

        int baseRow = (int)g_scroll_anim - 1;
        if (baseRow < 0) baseRow = 0;
        for (int vi = 0; vi < maxRows + 5; vi++) {
            int i = baseRow + vi;
            if (i < 0 || i >= g_results_count) continue;
            Result *r = &g_results[i];
            float extraX = 0.0f;
            float localRowH = (float)rowH;
            float fade = 1.0f;
            float gapCollapse = 0.0f;
            int rowWidth = w - dpi(20);

            if (r->removing) {
                float p = (float)r->remove_anim / 100.0f;
                /* stagger: top items progress slightly faster */
                float stagger = (float)vi * 0.05f;
                float p2 = (p - stagger*0.35f) / (1.0f - stagger*0.15f);
                if (p2 < 0.0f) p2 = 0.0f; if (p2 > 1.0f) p2 = 1.0f;
                float slidFrac = p2 * 0.30f; /* 0..0.30 width */
                extraX = slidFrac * (float)rowWidth; /* center -> right */
                float fadeT = slidFrac / 0.20f; if (fadeT < 0) fadeT = 0; if (fadeT > 1) fadeT = 1;
                fade = 1.0f - fadeT;
                float gapT = (slidFrac - 0.03f) / (0.11f - 0.03f);
                if (gapT < 0) gapT = 0; if (gapT > 1) gapT = 1;
                gapCollapse = gapT;
            } else if (r->enter_anim < 100) {
                float p = (float)r->enter_anim / 100.0f;
                if (p <= 0.0f) p = 0.30f; /* safety: never fully invisible */
                /* stagger: top items first, lower follow */
                float stagger = (float)vi * 0.06f;
                float p2 = (p - stagger*0.40f) / (1.0f - stagger*0.10f);
                if (p2 < 0.0f) p2 = 0.0f; if (p2 > 1.0f) p2 = 1.0f;
                float remain = 1.0f - p2;
                extraX = -remain * (float)rowWidth * 0.30f; /* left -> center */
                float slidIn = (1.0f - remain) * 0.30f;
                fade = slidIn / 0.20f; if (fade < 0) fade = 0; if (fade > 1) fade = 1;
                if (fade < 0.35f) fade = 0.35f; /* safety floor */
            }

            if (localRowH < 2.0f) continue;
            float fy = (float)(barH + dpi(6)) + ((float)i - g_scroll_anim) * (float)rowH;

            /* collapse gap for rows below a removing item / make space for entering item */
            if (!r->removing) {
                for (int k=0; k<i; k++) {
                    if (k<0 || k>=g_results_count) continue;
                    if (g_results[k].removing) {
                        float pk = (float)g_results[k].remove_anim / 100.0f;
                        float slidFracK = pk * 0.30f;
                        float gapT = (slidFracK - 0.03f) / (0.11f - 0.03f);
                        if (gapT < 0) gapT = 0; if (gapT > 1) gapT = 1;
                        fy -= (float)rowH * gapT;
                    } else if (g_results[k].enter_anim < 100) {
                        float pk = (float)g_results[k].enter_anim / 100.0f;
                        float slidFracK = pk * 0.30f; /* 0..0.30 */
                        float gapT = (slidFracK - 0.03f) / (0.11f - 0.03f);
                        if (gapT < 0) gapT = 0; if (gapT > 1) gapT = 1;
                        /* reverse of removal: rows below start pushed down, settle as item enters */
                        fy += (float)rowH * (1.0f - gapT);
                    }
                }
            }
            int ry = (int)fy;
            RECT rr = {dpi(10) + (int)extraX, ry, w-dpi(10) + (int)extraX, ry + (int)localRowH - dpi(2)};
            if (rr.bottom < barH || rr.top > h) continue;
            if (fade <= 0.01f) continue;
            COLORREF bgBase = RGB(34,38,44);
            bool hovered = (i == g_hover_result);
            if (i == g_selected || hovered) {
                /* Fill is pre-painted into the background buffer (same alpha as
                   the panel); only the outline is drawn here. */
                COLORREF bd = (i == g_selected) ? RGB(g_cfg.accent_r/2+20,g_cfg.accent_g/2+20,g_cfg.accent_b/2+40) : RGB(55,60,68);
                bd = blend_rgb(bd, bgBase, fade);
                HPEN sp = CreatePen(PS_SOLID,1,bd);
                HGDIOBJ op=SelectObject(hdc,sp);
                HGDIOBJ ob=SelectObject(hdc,GetStockObject(NULL_BRUSH));
                RoundRect(hdc, rr.left, rr.top, rr.right, rr.bottom, dpi(8), dpi(8));
                SelectObject(hdc,ob); SelectObject(hdc,op); DeleteObject(sp);
            }

            HICON ic = NULL;
            bool isFileLike = (wcscmp(r->kind,L"cmd")!=0 && wcscmp(r->kind,L"web")!=0 && wcscmp(r->kind,L"filter")!=0 && wcscmp(r->kind,L"term")!=0 && wcscmp(r->kind,L"calc")!=0 && wcscmp(r->kind,L"clip")!=0);
            if (isFileLike && fade > 0.15f) ic = get_file_icon(r->path, dpi(32));
            int iconX = rr.left + dpi(10);
            int iconY = ry + dpi(6);
            int isz = dpi(28);
            if (ic) {
                HRGN iconRgn = CreateRoundRectRgn(iconX, iconY, iconX+isz+1, iconY+isz+1, dpi(7), dpi(7));
                int saved = SaveDC(hdc);
                ExtSelectClipRgn(hdc, iconRgn, RGN_AND);
                DrawIconEx(hdc, iconX, iconY, ic, isz, isz, 0, NULL, DI_NORMAL);
                RestoreDC(hdc, saved);
                DeleteObject(iconRgn);
                HPEN ib = CreatePen(PS_SOLID, 1, blend_rgb(RGB(75,80,90), bgBase, fade));
                HGDIOBJ oib = SelectObject(hdc, ib);
                HGDIOBJ obg = SelectObject(hdc, GetStockObject(NULL_BRUSH));
                RoundRect(hdc, iconX, iconY, iconX+isz+1, iconY+isz+1, dpi(7), dpi(7));
                SelectObject(hdc, obg);
                SelectObject(hdc, oib); DeleteObject(ib);
                DestroyIcon(ic);
            } else if (wcscmp(r->kind,L"calc")==0) {
                HBRUSH cb = CreateSolidBrush(blend_rgb(RGB(60,70,90), bgBase, fade));
                HPEN cp = CreatePen(PS_SOLID,1,blend_rgb(RGB(110,140,200), bgBase, fade));
                HGDIOBJ ocb=SelectObject(hdc,cb); HGDIOBJ ocp=SelectObject(hdc,cp);
                RoundRect(hdc, iconX, iconY, iconX+isz+1, iconY+isz+1, dpi(6), dpi(6));
                SelectObject(hdc,ocp); DeleteObject(cp); SelectObject(hdc,ocb); DeleteObject(cb);
                HBRUSH db = CreateSolidBrush(blend_rgb(RGB(120,170,220), bgBase, fade));
                RECT drc = {iconX+dpi(4), iconY+dpi(4), iconX+isz-dpi(4), iconY+dpi(10)}; FillRect(hdc,&drc,db); DeleteObject(db);
                HPEN gp = CreatePen(PS_SOLID,1,blend_rgb(RGB(185,200,225), bgBase, fade)); HGDIOBJ ogp=SelectObject(hdc,gp);
                int gx=iconX+dpi(5), gy=iconY+dpi(13);
                for(int rr2=0;rr2<2;rr2++) for(int cc2=0;cc2<3;cc2++){ int bx=gx+cc2*dpi(6); int by=gy+rr2*dpi(5); Rectangle(hdc,bx,by,bx+dpi(4),by+dpi(3)); }
                SelectObject(hdc,ogp); DeleteObject(gp);
            } else if (wcscmp(r->kind,L"clip")==0) {
                HBRUSH cb = CreateSolidBrush(blend_rgb(RGB(70,66,52), bgBase, fade));
                HPEN cp = CreatePen(PS_SOLID,1,blend_rgb(RGB(180,160,110), bgBase, fade));
                HGDIOBJ ocb=SelectObject(hdc,cb); HGDIOBJ ocp=SelectObject(hdc,cp);
                RoundRect(hdc, iconX+dpi(3), iconY+dpi(3), iconX+isz-dpi(2), iconY+isz, dpi(4), dpi(4));
                SelectObject(hdc,ocp); DeleteObject(cp); SelectObject(hdc,ocb); DeleteObject(cb);
                HBRUSH cb2 = CreateSolidBrush(blend_rgb(RGB(150,140,110), bgBase, fade));
                RECT clipTop = {iconX+dpi(9), iconY+dpi(1), iconX+isz-dpi(8), iconY+dpi(6)}; FillRect(hdc,&clipTop,cb2); DeleteObject(cb2);
            } else {
                HBRUSH bb = CreateSolidBrush(blend_rgb(RGB(52,58,70), bgBase, fade));
                HPEN bp = CreatePen(PS_SOLID,1,blend_rgb(RGB(72,82,98), bgBase, fade));
                HGDIOBJ obb=SelectObject(hdc,bb); HGDIOBJ obp=SelectObject(hdc,bp);
                RoundRect(hdc, iconX, iconY, iconX+isz+1, iconY+isz+1, dpi(7), dpi(7));
                SelectObject(hdc,obp); DeleteObject(bp); SelectObject(hdc,obb); DeleteObject(bb);
                /* draw SVG icon */
                int svgId = svg_icon_id_for_result(r);
                if (svgId > 0) {
                    int iconSz = dpi(20);
                    draw_svg_icon(hdc, iconX + (isz - iconSz)/2 + 1, iconY + (isz - iconSz)/2 + 1, iconSz, svgId, (BYTE)(fade * 255.0f));
                } else {
                    WCHAR badge[4] = L"?";
                    if (wcscmp(r->kind,L"filter")==0) lstrcpynW(badge,L"/",4);
                    else if (wcscmp(r->kind,L"cmd")==0) lstrcpynW(badge,L">",4);
                    else if (wcscmp(r->kind,L"web")==0) lstrcpynW(badge,L"@",4);
                    else if (r->kind[0]) { badge[0]=r->kind[0]; badge[1]=0; }
                    SetTextColor(hdc, blend_rgb(RGB(140,180,235), bgBase, fade));
                    SelectObject(hdc, fsmall);
                    RECT br={iconX,iconY,iconX+isz+1,iconY+isz+1};
                    DrawTextW(hdc, badge, -1, &br, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_NOPREFIX);
                }
            }

            SelectObject(hdc, f);
            SetTextColor(hdc, blend_rgb(RGB(232,235,239), bgBase, fade));
            int textRightPad = dpi(18);
            bool showClose = g_showing_recents && (i == g_hover_result || i == g_selected || i == g_hover_close);
            if (showClose) textRightPad = dpi(40);
            RECT nameRc = {rr.left + dpi(52), ry + dpi(4), rr.right - textRightPad, ry + dpi(24)};
            DrawTextW(hdc, r->name, -1, &nameRc, DT_SINGLELINE | DT_LEFT | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);

            if (g_cfg.show_pins && r->pinned && g_showing_recents && fade > 0.2f) {
                int px = rr.right - (showClose?dpi(54):dpi(22));
                int py = ry + dpi(10);
                draw_svg_icon(hdc, px, py, dpi(16), 12, (BYTE)(fade * 255.0f));
            }

            SelectObject(hdc, fsmall);
            SetTextColor(hdc, blend_rgb(RGB(122,128,138), bgBase, fade));
            RECT pathRc = {rr.left + dpi(52), ry + dpi(22), rr.right - textRightPad, ry + dpi(40)};
            const WCHAR *sub = r->desc[0] ? r->desc : r->path;
            DrawTextW(hdc, sub, -1, &pathRc, DT_SINGLELINE | DT_LEFT | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);

            if (showClose && fade > 0.3f) {
                int cx = rr.right - dpi(28);
                int cy = ry + dpi(12);
                int cs = dpi(18);
                bool closeHover = (g_hover_close == i);
                if (closeHover) {
                    HBRUSH cb = CreateSolidBrush(blend_rgb(RGB(90,50,55), bgBase, fade));
                    HPEN cp = CreatePen(PS_SOLID,1,blend_rgb(RGB(140,70,75), bgBase, fade));
                    HGDIOBJ ocb=SelectObject(hdc,cb); HGDIOBJ ocp=SelectObject(hdc,cp);
                    RoundRect(hdc, cx, cy, cx+cs, cy+cs, dpi(5), dpi(5));
                    SelectObject(hdc,ocp); DeleteObject(cp); SelectObject(hdc,ocb); DeleteObject(cb);
                }
                HPEN xp = CreatePen(PS_SOLID, 1, blend_rgb(closeHover?RGB(255,170,170):RGB(160,160,165), bgBase, fade));
                HGDIOBJ oxp=SelectObject(hdc,xp);
                MoveToEx(hdc,cx+dpi(5),cy+dpi(5),NULL); LineTo(hdc,cx+cs-dpi(5),cy+cs-dpi(5));
                MoveToEx(hdc,cx+cs-dpi(5),cy+dpi(5),NULL); LineTo(hdc,cx+dpi(5),cy+cs-dpi(5));
                SelectObject(hdc,oxp); DeleteObject(xp);
            }
        }
        /* scrollbar */
        g_scrollbar_visible = false;
        if (maxScroll > 0) {
            int trackW = dpi(6);
            int trackX = w - dpi(12); /* inset from edge to avoid clipping */
            int trackY = barH + dpi(8);
            int trackH = h - barH - dpi(16);
            if (trackH > 20) {
                g_scrollbar_visible = true;
                /* wider hit area for easier grab */
                g_scrollbar_track.left = trackX - dpi(8);
                g_scrollbar_track.top = trackY;
                g_scrollbar_track.right = trackX + trackW + dpi(6);
                g_scrollbar_track.bottom = trackY + trackH;
                int thumbH = (maxRows * trackH) / g_results_count;
                if (thumbH < dpi(22)) thumbH = dpi(22);
                int maxThumbTravel = trackH - thumbH;
                int thumbY = trackY + (maxScroll > 0 ? (int)((g_scroll_anim / (float)maxScroll) * (float)maxThumbTravel) : 0);
                g_scrollbar_thumb.left = trackX - dpi(2);
                g_scrollbar_thumb.top = thumbY;
                g_scrollbar_thumb.right = trackX + trackW + dpi(2);
                g_scrollbar_thumb.bottom = thumbY + thumbH;
                HBRUSH tb = CreateSolidBrush(RGB(42,47,55));
                RECT trc = {trackX, trackY, trackX+trackW, trackY+trackH};
                HRGN trgn = CreateRoundRectRgn(trc.left, trc.top, trc.right, trc.bottom, dpi(4), dpi(4));
                FillRgn(hdc, trgn, tb); DeleteObject(trgn); DeleteObject(tb);
                COLORREF thumbCol = g_scrollbar_drag ? RGB((g_cfg.accent_r+40>255?255:g_cfg.accent_r+40),(g_cfg.accent_g+30>255?255:g_cfg.accent_g+30),(g_cfg.accent_b+20>255?255:g_cfg.accent_b+20)) : RGB(g_cfg.accent_r,g_cfg.accent_g,g_cfg.accent_b);
                HBRUSH th = CreateSolidBrush(thumbCol);
                HRGN rrgn = CreateRoundRectRgn(g_scrollbar_thumb.left, g_scrollbar_thumb.top, g_scrollbar_thumb.right, g_scrollbar_thumb.bottom, dpi(5), dpi(5));
                FillRgn(hdc, rrgn, th);
                DeleteObject(rrgn); DeleteObject(th);
            }
        }

        SelectClipRgn(hdc, NULL);
        DeleteObject(rgn);
        SelectObject(hdc, of);
        ui_font_done(f); ui_font_done(fsmall);
        }
    }

    /* settings panel */
    if (h > barH + 10 && g_settings_open) {
        HPEN sep = CreatePen(PS_SOLID, 1, RGB(45,49,56));
        HGDIOBJ op2=SelectObject(hdc,sep);
        MoveToEx(hdc, dpi(1), barH, NULL); LineTo(hdc, w-dpi(1), barH);
        SelectObject(hdc,op2); DeleteObject(sep);

        HFONT f = ui_font(dpi(15), FW_NORMAL);
        HFONT fb = ui_font(dpi(15), FW_SEMIBOLD);
        HFONT fsm = ui_font(dpi(13), FW_NORMAL);
        HGDIOBJ of=SelectObject(hdc,f);
        SetTextColor(hdc, RGB(210,214,220));
        int y = barH + dpi(16);
        int x = dpi(20);
        SelectObject(hdc,fb);
        TextOutW(hdc, x, y, L"Settings", 8);
        SelectObject(hdc,f);

        /* tabs + content box */
        RECT rGen, rApp, rPerf; settings_tab_rects(&rGen,&rApp,&rPerf);
        int rowY,rowH,infoY,sx,sy,sw,btnX,btnY,btnW,btnH;
        settings_layout(&rowY,&rowH,&infoY,&sx,&sy,&sw,&btnX,&btnY,&btnW,&btnH);

        /* content container (looks like real tabs) */
        int boxX = dpi(14);
        int boxY = rGen.bottom - dpi(1);
        int boxR = w - dpi(14);
        int boxB = btnY - dpi(10);
        if (boxB < boxY + dpi(80)) boxB = boxY + dpi(80);
        HBRUSH boxBrush = CreateSolidBrush(RGB(34,38,44));
        HPEN boxPen = CreatePen(PS_SOLID, 1, RGB(62,68,78));
        HGDIOBJ obx = SelectObject(hdc, boxBrush);
        HGDIOBJ opx = SelectObject(hdc, boxPen);
        RoundRect(hdc, boxX, boxY, boxR, boxB, dpi(10), dpi(10));
        SelectObject(hdc, opx); DeleteObject(boxPen);
        SelectObject(hdc, obx); DeleteObject(boxBrush);

        /* subtle top accent line inside box */
        HPEN boxAccent = CreatePen(PS_SOLID, 1, RGB(52,58,68));
        HGDIOBJ oac = SelectObject(hdc, boxAccent);
        MoveToEx(hdc, boxX + dpi(10), boxY + dpi(1), NULL);
        LineTo(hdc, boxR - dpi(10), boxY + dpi(1));
        SelectObject(hdc, oac); DeleteObject(boxAccent);

        for (int t=0;t<3;t++) {
            RECT tr = (t==0)?rGen:((t==1)?rApp:rPerf);
            bool active = (g_settings_tab==t);
            COLORREF tbg = active ? RGB(34,38,44) : RGB(42,46,54);
            COLORREF tbd = active ? RGB(g_cfg.accent_r,g_cfg.accent_g,g_cfg.accent_b) : RGB(60,64,72);
            HBRUSH tbb = CreateSolidBrush(tbg); HPEN tbp = CreatePen(PS_SOLID,1,tbd);
            HGDIOBJ otb=SelectObject(hdc,tbb); HGDIOBJ otp=SelectObject(hdc,tbp);
            RoundRect(hdc, tr.left, tr.top, tr.right, tr.bottom + dpi(6), dpi(8), dpi(8));
            SelectObject(hdc,otp); DeleteObject(tbp); SelectObject(hdc,otb); DeleteObject(tbb);
            if (active) {
                /* merge active tab into box */
                HBRUSH m = CreateSolidBrush(RGB(34,38,44));
                HPEN mp = CreatePen(PS_SOLID,1,RGB(34,38,44));
                HGDIOBJ om=SelectObject(hdc,m); HGDIOBJ omp=SelectObject(hdc,mp);
                RECT patch = {tr.left+1, boxY, tr.right-1, tr.bottom+dpi(7)};
                FillRect(hdc, &patch, m);
                SelectObject(hdc,omp); DeleteObject(mp); SelectObject(hdc,om); DeleteObject(m);
                /* cover top border line under active tab */
                HPEN bp2 = CreatePen(PS_SOLID,1,RGB(34,38,44));
                HGDIOBJ obp2 = SelectObject(hdc,bp2);
                MoveToEx(hdc, tr.left+2, boxY, NULL); LineTo(hdc, tr.right-2, boxY);
                SelectObject(hdc,obp2); DeleteObject(bp2);
                /* accent underline */
                HPEN ap = CreatePen(PS_SOLID,2,RGB(g_cfg.accent_r,g_cfg.accent_g,g_cfg.accent_b));
                HGDIOBJ oap=SelectObject(hdc,ap);
                MoveToEx(hdc, tr.left+dpi(8), tr.bottom-dpi(2), NULL); LineTo(hdc, tr.right-dpi(8), tr.bottom-dpi(2));
                SelectObject(hdc,oap); DeleteObject(ap);
            }
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, active ? RGB(240,244,248) : RGB(150,156,164));
            RECT trText = tr;
            DrawTextW(hdc, (t==0)?L"General":((t==1)?L"Appearance":L"Performance"), -1, &trText, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_NOPREFIX);
        }

        if (g_settings_tab == 0) {
            /* rows */
            const WCHAR* labels[11] = { L"Show Recents", L"Run at Startup", L"Animations", L"Show Pins", L"Private mode (/p)", L"Fuzzy search", L"Calculator", L"Calc degrees (trig)", L"Unit conversions", L"Online currency rates", L"Folder sizes (slow)" };
            int vals[11] = { g_cfg.show_recents?1:0, g_cfg.run_at_startup?1:0, g_cfg.animations_enabled?1:0, g_cfg.show_pins?1:0, g_cfg.private_mode?1:0, g_cfg.fuzzy_search?1:0, g_cfg.calc_enabled?1:0, g_cfg.calc_degrees?1:0, g_cfg.conversions_enabled?1:0, g_cfg.currency_online?1:0, g_cfg.folder_sizes?1:0 };
            for (int i=0;i<11;i++) {
                SetTextColor(hdc, RGB(185,190,198));
                TextOutW(hdc, x, rowY + i*rowH, labels[i], lstrlenW(labels[i]));
                int t = g_toggle_anim[i]; /* 0..100 */
                int tx = w - dpi(70);
                int ty = rowY + i*rowH + dpi(2);
                int tw = dpi(36); int th = dpi(18);
                int bgR = 70 + (g_cfg.accent_r-70)*t/100;
                int bgG = 74 + (g_cfg.accent_g-74)*t/100;
                int bgB = 82 + (g_cfg.accent_b-82)*t/100;
                HBRUSH tb = CreateSolidBrush(RGB(bgR,bgG,bgB));
                HGDIOBJ ob=SelectObject(hdc,tb);
                HPEN tp = CreatePen(PS_SOLID,1, RGB(bgR+15>255?255:bgR+15,bgG+15>255?255:bgG+15,bgB+15>255?255:bgB+15));
                HGDIOBJ opn=SelectObject(hdc,tp);
                RoundRect(hdc, tx, ty, tx+tw, ty+th, th, th);
                SelectObject(hdc,opn); DeleteObject(tp);
                SelectObject(hdc,ob); DeleteObject(tb);
                int kmin = tx+3; int kmax = tx+tw-th+3; int kx = kmin + (kmax-kmin)*t/100; int ky = ty+3; int ks = th-6;
                HBRUSH kb = CreateSolidBrush(RGB(240,242,245)); HGDIOBJ ob2=SelectObject(hdc,kb);
                HPEN kp = CreatePen(PS_SOLID,1,RGB(240,242,245)); HGDIOBJ opk=SelectObject(hdc,kp);
                Ellipse(hdc, kx, ky, kx+ks, ky+ks);
                SelectObject(hdc,opk); DeleteObject(kp); SelectObject(hdc,ob2); DeleteObject(kb);
                SetTextColor(hdc, t>50?RGB(g_cfg.accent_r,g_cfg.accent_g,g_cfg.accent_b):RGB(130,135,142));
                const WCHAR* vt = t>50 ? L"On" : L"Off";
                TextOutW(hdc, tx - dpi(34), rowY + i*rowH, vt, lstrlenW(vt));
            }

            /* clear recents button */
            int crX = dpi(20); int crY = rowY + 11*rowH + dpi(2); int crW = dpi(110); int crH = dpi(28);
            HBRUSH cgb = CreateSolidBrush(g_ui_hover==2?RGB(70,74,82):RGB(52,56,63)); HGDIOBJ ocb=SelectObject(hdc,cgb);
            HPEN cbp = CreatePen(PS_SOLID,1,RGB(80,86,96)); HGDIOBJ ocp2=SelectObject(hdc,cbp);
            RoundRect(hdc, crX,crY,crX+crW,crY+crH, dpi(6), dpi(6));
            SelectObject(hdc,ocp2); DeleteObject(cbp); SelectObject(hdc,ocb); DeleteObject(cgb);
            SetTextColor(hdc, RGB(210,214,220));
            RECT crc={crX,crY,crX+crW,crY+crH}; DrawTextW(hdc, L"Clear Recents", -1, &crc, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_NOPREFIX);

            /* hotkey button */
            WCHAR hkLabel[96]; WCHAR hkName[64]; hotkey_to_string(g_cfg.hotkey_mod, g_cfg.hotkey_vk, hkName, 64);
            if (g_hotkey_capture) wsprintfW(hkLabel, L"Hotkey: Press keys...");
            else wsprintfW(hkLabel, L"Hotkey: %s", hkName);
            int hkX = crX + crW + dpi(12); int hkY = crY; int hkW = dpi(210); int hkH = dpi(28);
            HBRUSH hkb = CreateSolidBrush(g_ui_hover==5?RGB(70,74,82):(g_hotkey_capture?RGB(70,58,58):RGB(52,56,63))); HGDIOBJ ohkb=SelectObject(hdc,hkb);
            HPEN hkp = CreatePen(PS_SOLID,1,g_hotkey_capture?RGB(g_cfg.accent_r,g_cfg.accent_g,g_cfg.accent_b):RGB(80,86,96)); HGDIOBJ ohkp=SelectObject(hdc,hkp);
            RoundRect(hdc, hkX,hkY,hkX+hkW,hkY+hkH, dpi(6), dpi(6));
            SelectObject(hdc,ohkp); DeleteObject(hkp); SelectObject(hdc,ohkb); DeleteObject(hkb);
            SetTextColor(hdc, RGB(210,214,220));
            RECT hkrc={hkX,hkY,hkX+hkW,hkY+hkH}; DrawTextW(hdc, hkLabel, -1, &hkrc, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_NOPREFIX);

            /* reset button */
            HBRUSH bgb = CreateSolidBrush(g_ui_hover==1?RGB(70,74,82):RGB(52,56,63)); HGDIOBJ obb=SelectObject(hdc,bgb);
            HPEN bbp = CreatePen(PS_SOLID,1,RGB(80,86,96)); HGDIOBJ obp2=SelectObject(hdc,bbp);
            RoundRect(hdc, btnX,btnY,btnX+btnW,btnY+btnH, dpi(6), dpi(6));
            SelectObject(hdc,obp2); DeleteObject(bbp); SelectObject(hdc,obb); DeleteObject(bgb);
            SetTextColor(hdc, RGB(210,214,220));
            RECT brc={btnX,btnY,btnX+btnW,btnY+btnH}; DrawTextW(hdc, L"Reset Settings", -1, &brc, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_NOPREFIX);
        } else if (g_settings_tab == 1) {
            /* Appearance tab */
            SetTextColor(hdc, RGB(185,190,198));
            TextOutW(hdc, x, rowY, L"UI Scale", 8);
            int sxx = x + dpi(90); int syy = rowY + dpi(7); int sww = dpi(220); int shh = dpi(4);
            HBRUSH sbb = CreateSolidBrush(RGB(70,74,82)); RECT srr={sxx,syy,sxx+sww,syy+shh}; FillRect(hdc,&srr,sbb); DeleteObject(sbb);
            int fillW = (sww * (g_cfg.ui_scale - 85)) / (125-85);
            HBRUSH sfb = CreateSolidBrush(RGB(g_cfg.accent_r,g_cfg.accent_g,g_cfg.accent_b)); RECT sfr={sxx,syy,sxx+fillW,syy+shh}; FillRect(hdc,&sfr,sfb); DeleteObject(sfb);
            int kpx = sxx + fillW - dpi(5); int kpy = syy - dpi(5);
            HBRUSH kbb = CreateSolidBrush(RGB(230,235,240)); HGDIOBJ okb=SelectObject(hdc,kbb); HPEN kpp=CreatePen(PS_SOLID,1,RGB(230,235,240)); HGDIOBJ okp=SelectObject(hdc,kpp);
            Ellipse(hdc,kpx,kpy,kpx+dpi(14),kpy+dpi(14)); SelectObject(hdc,okp); DeleteObject(kpp); SelectObject(hdc,okb); DeleteObject(kbb);
            WCHAR buf[32]; wsprintfW(buf, L"%d%%", g_cfg.ui_scale);
            SetTextColor(hdc, RGB(150,155,162)); TextOutW(hdc, sxx+sww+dpi(12), rowY, buf, lstrlenW(buf));

            /* Window opacity */
            SetTextColor(hdc, RGB(185,190,198));
            TextOutW(hdc, x, rowY + dpi(34), L"Opacity", 7);
            int osx = x + dpi(90); int osy = rowY + dpi(34) + dpi(7); int osw = dpi(220); int oshh = dpi(4);
            HBRUSH osbb = CreateSolidBrush(RGB(70,74,82)); RECT osrr={osx,osy,osx+osw,osy+oshh}; FillRect(hdc,&osrr,osbb); DeleteObject(osbb);
            int ofillW = (osw * (g_cfg.window_alpha - 40)) / (100-40);
            HBRUSH osfb = CreateSolidBrush(RGB(g_cfg.accent_r,g_cfg.accent_g,g_cfg.accent_b)); RECT osfr={osx,osy,osx+ofillW,osy+oshh}; FillRect(hdc,&osfr,osfb); DeleteObject(osfb);
            int okpx = osx + ofillW - dpi(5); int okpy = osy - dpi(5);
            HBRUSH okbb = CreateSolidBrush(RGB(230,235,240)); HGDIOBJ ookb=SelectObject(hdc,okbb); HPEN okpp=CreatePen(PS_SOLID,1,RGB(230,235,240)); HGDIOBJ ookp=SelectObject(hdc,okpp);
            Ellipse(hdc,okpx,okpy,okpx+dpi(14),okpy+dpi(14)); SelectObject(hdc,ookp); DeleteObject(okpp); SelectObject(hdc,ookb); DeleteObject(okbb);
            WCHAR obuf[32]; wsprintfW(obuf, L"%d%%", g_cfg.window_alpha);
            SetTextColor(hdc, RGB(150,155,162)); TextOutW(hdc, osx+osw+dpi(12), rowY + dpi(34), obuf, lstrlenW(obuf));

            /* Accent color */
            SetTextColor(hdc, RGB(185,190,198));
            TextOutW(hdc, x, rowY + dpi(78), L"Accent color", 12);
            int swY = rowY + dpi(104);
            int sz = dpi(22); int gap = dpi(8);
            for(int i=0;i<7;i++){
                int r,g,b; get_accent_preset(i,&r,&g,&b);
                int sxi = x + i*(sz+gap);
                HBRUSH bb = CreateSolidBrush(RGB(r,g,b));
                HPEN bp = CreatePen(PS_SOLID, 2, (g_cfg.accent_r==r && g_cfg.accent_g==g && g_cfg.accent_b==b) ? RGB(255,255,255) : RGB(70,74,82));
                HGDIOBJ obb=SelectObject(hdc,bb); HGDIOBJ obp=SelectObject(hdc,bp);
                RoundRect(hdc, sxi, swY, sxi+sz, swY+sz, dpi(6), dpi(6));
                SelectObject(hdc,obp); DeleteObject(bp); SelectObject(hdc,obb); DeleteObject(bb);
            }
            /* custom button */
            int cxi = x + 7*(sz+gap);
            HBRUSH cb2 = CreateSolidBrush(RGB(52,56,63)); HPEN cp2 = CreatePen(PS_SOLID,1,RGB(90,96,106));
            HGDIOBJ ocb2=SelectObject(hdc,cb2); HGDIOBJ ocp3=SelectObject(hdc,cp2);
            RoundRect(hdc, cxi, swY, cxi+dpi(72), swY+sz, dpi(6), dpi(6));
            SelectObject(hdc,ocp3); DeleteObject(cp2); SelectObject(hdc,ocb2); DeleteObject(cb2);
            SetTextColor(hdc, RGB(210,214,220));
            RECT cbr={cxi,swY,cxi+dpi(72),swY+sz}; DrawTextW(hdc, L"Custom...", -1, &cbr, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_NOPREFIX);

            /* preview */
            SetTextColor(hdc, RGB(130,136,145));
            WCHAR abuf[64]; wsprintfW(abuf, L"RGB(%d, %d, %d)", g_cfg.accent_r, g_cfg.accent_g, g_cfg.accent_b);
            TextOutW(hdc, x, swY + dpi(34), abuf, lstrlenW(abuf));

            /* default web provider */
            SetTextColor(hdc, RGB(185,190,198));
            TextOutW(hdc, x, swY + dpi(62), L"Web search", 10);
            int pbtnX = x + dpi(100); int pbtnY = swY + dpi(56); int pbtnW = dpi(120); int pbtnH = dpi(28);
            HBRUSH pbb = CreateSolidBrush(g_ui_hover==3?RGB(70,74,82):RGB(52,56,63)); HPEN pbp = CreatePen(PS_SOLID,1,RGB(80,86,96));
            HGDIOBJ opbb=SelectObject(hdc,pbb); HGDIOBJ opbp=SelectObject(hdc,pbp);
            RoundRect(hdc, pbtnX,pbtnY,pbtnX+pbtnW,pbtnY+pbtnH,dpi(6),dpi(6));
            SelectObject(hdc,opbp); DeleteObject(pbp); SelectObject(hdc,opbb); DeleteObject(pbb);
            SetTextColor(hdc, RGB(210,214,220));
            RECT prc={pbtnX,pbtnY,pbtnX+pbtnW,pbtnY+pbtnH}; DrawTextW(hdc, search_provider_name(), -1, &prc, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_NOPREFIX);

            /* clear icon cache */
            int cbtnX = pbtnX + pbtnW + dpi(12); int cbtnY = pbtnY; int cbtnW = dpi(120); int cbtnH = dpi(28);
            HBRUSH cbb = CreateSolidBrush(g_ui_hover==4?RGB(70,74,82):RGB(52,56,63)); HPEN cbp2 = CreatePen(PS_SOLID,1,RGB(80,86,96));
            HGDIOBJ ocbb=SelectObject(hdc,cbb); HGDIOBJ ocbp2=SelectObject(hdc,cbp2);
            RoundRect(hdc, cbtnX,cbtnY,cbtnX+cbtnW,cbtnY+cbtnH,dpi(6),dpi(6));
            SelectObject(hdc,ocbp2); DeleteObject(cbp2); SelectObject(hdc,ocbb); DeleteObject(cbb);
            SetTextColor(hdc, RGB(210,214,220));
            RECT crc2={cbtnX,cbtnY,cbtnX+cbtnW,cbtnY+cbtnH}; DrawTextW(hdc, L"Clear Icon Cache", -1, &crc2, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_NOPREFIX);

            /* reset button */
            HBRUSH bgb = CreateSolidBrush(g_ui_hover==1?RGB(70,74,82):RGB(52,56,63)); HGDIOBJ obb=SelectObject(hdc,bgb);
            HPEN bbp = CreatePen(PS_SOLID,1,RGB(80,86,96)); HGDIOBJ obp2=SelectObject(hdc,bbp);
            RoundRect(hdc, btnX,btnY,btnX+btnW,btnY+btnH, dpi(6), dpi(6));
            SelectObject(hdc,obp2); DeleteObject(bbp); SelectObject(hdc,obb); DeleteObject(bgb);
            SetTextColor(hdc, RGB(210,214,220));
            RECT brc={btnX,btnY,btnX+btnW,btnY+btnH}; DrawTextW(hdc, L"Reset Settings", -1, &brc, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_NOPREFIX);

        } else {
            /* Performance tab */
            const WCHAR *plabels[8] = {
                L"Optimize (performance)",
                L"Reuse render buffer",
                L"Cache GDI objects",
                L"Icon pack I/O",
                L"Caret redraw",
                L"Static memory (restart)",
                L"Persistent worker",
                L"Search buckets"
            };
            int pvals[8] = {
                g_cfg.optimize?1:0, g_cfg.opt_render_buf?1:0, g_cfg.opt_gdi_cache?1:0,
                g_cfg.opt_icon_io?1:0, g_cfg.opt_caret?1:0, g_cfg.opt_static_mem?1:0,
                g_cfg.opt_worker?1:0, g_cfg.opt_buckets?1:0
            };
            int visibleRows = g_cfg.optimize ? 8 : 1;
            for (int i=0;i<visibleRows;i++) {
                SetTextColor(hdc, (i==0) ? RGB(205,210,218) : RGB(175,181,190));
                TextOutW(hdc, x, rowY + i*rowH, plabels[i], lstrlenW(plabels[i]));
                int t = g_perf_anim[i];
                int tx = w - dpi(70);
                int ty = rowY + i*rowH + dpi(2);
                int tw = dpi(36); int th = dpi(18);
                int bgR = 70 + (g_cfg.accent_r-70)*t/100;
                int bgG = 74 + (g_cfg.accent_g-74)*t/100;
                int bgB = 82 + (g_cfg.accent_b-82)*t/100;
                HBRUSH tb = CreateSolidBrush(RGB(bgR,bgG,bgB));
                HGDIOBJ ob=SelectObject(hdc,tb);
                HPEN tp = CreatePen(PS_SOLID,1, RGB(bgR+15>255?255:bgR+15,bgG+15>255?255:bgG+15,bgB+15>255?255:bgB+15));
                HGDIOBJ opn=SelectObject(hdc,tp);
                RoundRect(hdc, tx, ty, tx+tw, ty+th, th, th);
                SelectObject(hdc,opn); DeleteObject(tp);
                SelectObject(hdc,ob); DeleteObject(tb);
                int kmin = tx+3; int kmax = tx+tw-th+3; int kx = kmin + (kmax-kmin)*t/100; int ky = ty+3; int ks = th-6;
                HBRUSH kb = CreateSolidBrush(RGB(240,242,245)); HGDIOBJ ob2=SelectObject(hdc,kb);
                HPEN kp = CreatePen(PS_SOLID,1,RGB(240,242,245)); HGDIOBJ opk=SelectObject(hdc,kp);
                Ellipse(hdc, kx, ky, kx+ks, ky+ks);
                SelectObject(hdc,opk); DeleteObject(kp); SelectObject(hdc,ob2); DeleteObject(kb);
                SetTextColor(hdc, t>50?RGB(g_cfg.accent_r,g_cfg.accent_g,g_cfg.accent_b):RGB(130,135,142));
                const WCHAR* vt = t>50 ? L"On" : L"Off";
                TextOutW(hdc, tx - dpi(34), rowY + i*rowH, vt, lstrlenW(vt));
            }
            if (!g_cfg.optimize) {
                SetTextColor(hdc, RGB(120,126,134));
                TextOutW(hdc, x, rowY + rowH + dpi(4), L"Turn on Optimize to configure the options.", 44);
            }
            /* reset button */
            HBRUSH bgb = CreateSolidBrush(g_ui_hover==1?RGB(70,74,82):RGB(52,56,63)); HGDIOBJ obb=SelectObject(hdc,bgb);
            HPEN bbp = CreatePen(PS_SOLID,1,RGB(80,86,96)); HGDIOBJ obp2=SelectObject(hdc,bbp);
            RoundRect(hdc, btnX,btnY,btnX+btnW,btnY+btnH, dpi(6), dpi(6));
            SelectObject(hdc,obp2); DeleteObject(bbp); SelectObject(hdc,obb); DeleteObject(bgb);
            SetTextColor(hdc, RGB(210,214,220));
            RECT brc={btnX,btnY,btnX+btnW,btnY+btnH}; DrawTextW(hdc, L"Reset Settings", -1, &brc, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_NOPREFIX);
        }

        /* bottom footer bar */
        int footH = dpi(28);
        int footY = h - footH;
        if (footY > btnY + btnH + dpi(8)) {
            HPEN sep2 = CreatePen(PS_SOLID, 1, RGB(45,49,56));
            HGDIOBJ osp2=SelectObject(hdc,sep2);
            MoveToEx(hdc, dpi(1), footY, NULL); LineTo(hdc, w-dpi(1), footY);
            SelectObject(hdc,osp2); DeleteObject(sep2);

            HFONT fs = ui_font(dpi(13), FW_NORMAL);
            HGDIOBJ ofs=SelectObject(hdc,fs);
            SetTextColor(hdc, RGB(130,136,145));
            WCHAR ramBuf[64];
            wsprintfW(ramBuf, L"RAM: %lu MB (app)", (unsigned long)g_ram_used_mb);
            TextOutW(hdc, x, footY + (footH - dpi(14))/2, ramBuf, lstrlenW(ramBuf));

            const WCHAR *prefix = L"Made by ";
            const WCHAR *name = L"v0idlash";
            SIZE sp, sn; GetTextExtentPoint32W(hdc, prefix, lstrlenW(prefix), &sp); GetTextExtentPoint32W(hdc, name, lstrlenW(name), &sn);
            int totalW2 = sp.cx + sn.cx;
            int rx = w - dpi(16) - totalW2;
            int ry = footY + (footH - sp.cy)/2;
            SetTextColor(hdc, RGB(150,155,162));
            TextOutW(hdc, rx, ry, prefix, lstrlenW(prefix));
            SetTextColor(hdc, g_link_hover ? RGB(120,185,255) : RGB(90,160,255));
            TextOutW(hdc, rx + sp.cx, ry, name, lstrlenW(name));
            HPEN ulp = CreatePen(PS_SOLID, 1, g_link_hover ? RGB(120,185,255) : RGB(90,160,255));
            HGDIOBJ oul=SelectObject(hdc,ulp);
            MoveToEx(hdc, rx+sp.cx, ry+sn.cy-1, NULL); LineTo(hdc, rx+sp.cx+sn.cx, ry+sn.cy-1);
            SelectObject(hdc,oul); DeleteObject(ulp);
            SetRect(&g_link_rect, rx+sp.cx, ry, rx+sp.cx+sn.cx, ry+sn.cy);
            SelectObject(hdc,ofs); ui_font_done(fs);
        } else {
            SetRectEmpty(&g_link_rect);
        }

        SelectObject(hdc,of);
        ui_font_done(f); ui_font_done(fb); ui_font_done(fsm);
    }
}

/* Fade only the row content (GDI-drawn pixels still have alpha 0 at this
   point), never the panel background (alpha == window alpha). Previously this
   multiplied the alpha of every pixel in the row rectangle, which dimmed the
   panel behind the row and produced those lighter horizontal bands while rows
   were animating in or out. */
static void modulate_rect_alpha(uint32_t *px, int W, int H, int x0,int y0,int x1,int y1, float aMul, int textA) {
    if (aMul >= 0.999f) return;
    if (aMul < 0.0f) aMul = 0.0f;
    if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0;
    if (x1 > W) x1 = W; if (y1 > H) y1 = H;
    int m = (int)(aMul * 256.0f);
    int na = (textA * m) >> 8;
    if (na > 255) na = 255;
    if (na < 1) na = 1;
    for (int y=y0; y<y1; y++) {
        uint32_t *row = px + y*W;
        for (int x=x0; x<x1; x++) {
            uint32_t p = row[x];
            unsigned a = (p >> 24) & 255;
            if (a) continue; /* panel background / border: keep as-is */
            unsigned b = (p & 255);
            unsigned g = (p >> 8) & 255;
            unsigned r = (p >> 16) & 255;
            if (!(r|g|b)) continue;
            /* Leave RGB non-premultiplied; premultiply() runs right after this
               and will scale RGB by the alpha we set here. */
            row[x] = ((uint32_t)na<<24) | (r<<16) | (g<<8) | b;
        }
    }
}

static void apply_row_alpha_compositor(uint32_t *px, int W, int H, int globalA) {
    if (g_settings_open || g_results_count <= 0) return;
    int textA = content_alpha_for_bg(globalA);
    int barH = g_slim_h;
    int rowH = dpi(44);
    int maxRows = (g_win_h - barH - dpi(10)) / rowH; if (maxRows < 1) maxRows = 1;
    int start = (int)floorf(g_scroll_anim); if (start < 0) start = 0;
    int end = start + maxRows + 3; if (end > g_results_count) end = g_results_count;
    for (int i=start; i<end; i++) {
        Result *r = &g_results[i];
        float extraX = 0.0f;
        float fade = 1.0f;
        int vi = i - start;
        int rowWidth = W - dpi(20);
        if (r->removing) {
            float p = (float)r->remove_anim / 100.0f;
            float stagger = (float)vi * 0.05f;
            float p2 = (p - stagger*0.35f) / (1.0f - stagger*0.15f);
            if (p2 < 0.0f) p2 = 0.0f; if (p2 > 1.0f) p2 = 1.0f;
            float slidFrac = p2 * 0.30f;
            extraX = slidFrac * (float)rowWidth;
            float fadeT = slidFrac / 0.20f; if (fadeT < 0) fadeT = 0; if (fadeT > 1) fadeT = 1;
            fade = 1.0f - fadeT;
        } else if (r->enter_anim < 100) {
            float p = (float)r->enter_anim / 100.0f;
            if (p <= 0.0f) p = 0.30f;
            float stagger = (float)vi * 0.06f;
            float p2 = (p - stagger*0.40f) / (1.0f - stagger*0.10f);
            if (p2 < 0.0f) p2 = 0.0f; if (p2 > 1.0f) p2 = 1.0f;
            float remain = 1.0f - p2;
            extraX = -remain * (float)rowWidth * 0.30f;
            float slidIn = (1.0f - remain) * 0.30f;
            fade = slidIn / 0.20f; if (fade < 0) fade = 0; if (fade > 1) fade = 1;
            if (fade < 0.35f) fade = 0.35f;
        }
        if (fade >= 0.999f) continue;
        float fy = (float)(barH + dpi(6)) + ((float)i - g_scroll_anim) * (float)rowH;
        if (!r->removing) {
            for (int k=0; k<i; k++) {
                if (g_results[k].removing) {
                    float pk = (float)g_results[k].remove_anim / 100.0f;
                    float slidFracK = pk * 0.30f;
                    float gapT = (slidFracK - 0.03f) / (0.11f - 0.03f);
                    if (gapT < 0) gapT = 0; if (gapT > 1) gapT = 1;
                    fy -= (float)rowH * gapT;
                } else if (g_results[k].enter_anim < 100) {
                    float pk = (float)g_results[k].enter_anim / 100.0f;
                    float slidFracK = pk * 0.30f;
                    float gapT = (slidFracK - 0.03f) / (0.11f - 0.03f);
                    if (gapT < 0) gapT = 0; if (gapT > 1) gapT = 1;
                    fy += (float)rowH * (1.0f - gapT);
                }
            }
        }
        int ry = (int)fy;
        int x0 = dpi(10) + (int)extraX;
        int x1 = W - dpi(10) + (int)extraX;
        int y0 = ry;
        int y1 = ry + rowH - dpi(2);
        /* expand a bit for rounded corners/antialiasing */
        modulate_rect_alpha(px, W, H, x0-2, y0-2, x1+2, y1+2, fade, textA);
    }
}

/* Paint selected/hovered row pills into the background buffer before the
   GDI pass. They keep the panel's alpha, so a selected row no longer looks
   like a denser translucent band on top of the panel. */
static void paint_row_backgrounds(uint32_t *px, int W, int H, int alpha) {
    if (g_settings_open || g_results_count <= 0) return;
    if (g_results_count == 1 && wcscmp(g_results[0].kind, L"msg") == 0) return;
    int barH = g_slim_h;
    int rowH = dpi(44);
    int maxRows = (H - barH - dpi(10)) / rowH; if (maxRows < 1) maxRows = 1;
    int baseRow = (int)g_scroll_anim - 1;
    if (baseRow < 0) baseRow = 0;
    COLORREF panelBg = RGB(17,18,20);
    uint32_t a = (uint32_t)(unsigned char)alpha;
    for (int vi = 0; vi < maxRows + 5; vi++) {
        int i = baseRow + vi;
        if (i < 0 || i >= g_results_count) continue;
        if (i != g_selected && i != g_hover_result) continue;
        Result *r = &g_results[i];
        float extraX = 0.0f;
        float fade = 1.0f;
        int rowWidth = W - dpi(20);
        if (r->removing) {
            float p = (float)r->remove_anim / 100.0f;
            float stagger = (float)vi * 0.05f;
            float p2 = (p - stagger*0.35f) / (1.0f - stagger*0.15f);
            if (p2 < 0.0f) p2 = 0.0f; if (p2 > 1.0f) p2 = 1.0f;
            float slidFrac = p2 * 0.30f;
            extraX = slidFrac * (float)rowWidth;
            float fadeT = slidFrac / 0.20f; if (fadeT < 0) fadeT = 0; if (fadeT > 1) fadeT = 1;
            fade = 1.0f - fadeT;
        } else if (r->enter_anim < 100) {
            float p = (float)r->enter_anim / 100.0f;
            if (p <= 0.0f) p = 0.30f;
            float stagger = (float)vi * 0.06f;
            float p2 = (p - stagger*0.40f) / (1.0f - stagger*0.10f);
            if (p2 < 0.0f) p2 = 0.0f; if (p2 > 1.0f) p2 = 1.0f;
            float remain = 1.0f - p2;
            extraX = -remain * (float)rowWidth * 0.30f;
            float slidIn = (1.0f - remain) * 0.30f;
            fade = slidIn / 0.20f; if (fade < 0) fade = 0; if (fade > 1) fade = 1;
            if (fade < 0.35f) fade = 0.35f;
        }
        if (fade <= 0.01f) continue;
        float fy = (float)(barH + dpi(6)) + ((float)i - g_scroll_anim) * (float)rowH;
        if (!r->removing) {
            for (int k = 0; k < i; k++) {
                if (k < 0 || k >= g_results_count) continue;
                if (g_results[k].removing) {
                    float pk = (float)g_results[k].remove_anim / 100.0f;
                    float slidFracK = pk * 0.30f;
                    float gapT = (slidFracK - 0.03f) / (0.11f - 0.03f);
                    if (gapT < 0) gapT = 0; if (gapT > 1) gapT = 1;
                    fy -= (float)rowH * gapT;
                } else if (g_results[k].enter_anim < 100) {
                    float pk = (float)g_results[k].enter_anim / 100.0f;
                    float slidFracK = pk * 0.30f;
                    float gapT = (slidFracK - 0.03f) / (0.11f - 0.03f);
                    if (gapT < 0) gapT = 0; if (gapT > 1) gapT = 1;
                    fy += (float)rowH * (1.0f - gapT);
                }
            }
        }
        int ry = (int)fy;
        if (ry + rowH < barH || ry > H) continue;
        COLORREF bg = (i == g_selected) ? RGB(45,50,58) : RGB(40,44,50);
        bg = blend_rgb(bg, panelBg, fade); /* dissolve into panel while animating */
        uint32_t rgb = (uint32_t)GetRValue(bg) | ((uint32_t)GetGValue(bg) << 8) | ((uint32_t)GetBValue(bg) << 16);
        fill_round_rect_bg(px, W, H,
            dpi(10) + (int)extraX, ry,
            W - dpi(10) + (int)extraX, ry + rowH - dpi(2),
            dpi(8), rgb, a);
    }
}

static HDC g_frame_dc = NULL;
static HBITMAP g_frame_dib = NULL;
static HGDIOBJ g_frame_old_bmp = NULL;
static void *g_frame_bits = NULL;
static int g_frame_w = 0, g_frame_h = 0;

static void frame_buffer_free(void) {
    if (g_frame_dc) {
        if (g_frame_old_bmp) SelectObject(g_frame_dc, g_frame_old_bmp);
        if (g_frame_dib) DeleteObject(g_frame_dib);
        DeleteDC(g_frame_dc);
    }
    g_frame_dc = NULL; g_frame_dib = NULL; g_frame_old_bmp = NULL;
    g_frame_bits = NULL; g_frame_w = 0; g_frame_h = 0;
}

static bool frame_buffer_ensure(int w, int h) {
    if (g_frame_dc && g_frame_w == w && g_frame_h == h) return true;
    frame_buffer_free();
    BITMAPINFO bi; ZeroMemory(&bi, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC screen = GetDC(NULL);
    g_frame_dc = CreateCompatibleDC(screen);
    g_frame_dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &g_frame_bits, NULL, 0);
    ReleaseDC(NULL, screen);
    if (!g_frame_dc || !g_frame_dib || !g_frame_bits) { frame_buffer_free(); return false; }
    g_frame_old_bmp = SelectObject(g_frame_dc, g_frame_dib);
    g_frame_w = w; g_frame_h = h;
    return true;
}

static void apply_frame(HWND hwnd, int alpha, int yoff) {
    BITMAPINFO bi; ZeroMemory(&bi, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = g_win_w;
    bi.bmiHeader.biHeight = -g_win_h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void *bits = NULL;
    bool reuse = (g_cfg.optimize && g_cfg.opt_render_buf);
    HDC screen = GetDC(NULL);
    HDC mem; HBITMAP dib = NULL; HGDIOBJ oldBmp = NULL;
    if (reuse) {
        if (!frame_buffer_ensure(g_win_w, g_win_h)) { ReleaseDC(NULL, screen); return; }
        mem = g_frame_dc; bits = g_frame_bits;
    } else {
        mem = CreateCompatibleDC(screen);
        dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
        if (!dib || !bits) { if(dib) DeleteObject(dib); DeleteDC(mem); ReleaseDC(NULL,screen); return; }
        oldBmp = SelectObject(mem, dib);
    }

    uint32_t *px = (uint32_t*)bits;
    int a = alpha; if (a<0) a=0; if (a>255) a=255;
    uint32_t bg = (clamp_u8((17*a)/255)) | (clamp_u8((18*a)/255)<<8) | (clamp_u8((20*a)/255)<<16) | (clamp_u8(a)<<24);
    uint32_t border = (clamp_u8((45*a)/255)) | (clamp_u8((49*a)/255)<<8) | (clamp_u8((56*a)/255)<<16) | (clamp_u8(a)<<24);
    fill_round_rect(px, g_win_w, g_win_h, dpi(14), bg, border);
    paint_row_backgrounds(px, g_win_w, g_win_h, a);
    draw_ui(mem, g_win_w, g_win_h, a);
    apply_row_alpha_compositor(px, g_win_w, g_win_h, a);
    premultiply(px, g_win_w, g_win_h, a);

    POINT dst; dst.x = g_base_x; dst.y = g_base_y + yoff;
    SIZE sz; sz.cx = g_win_w; sz.cy = g_win_h;
    POINT src; src.x = 0; src.y = 0;
    BLENDFUNCTION bf; bf.BlendOp = AC_SRC_OVER; bf.BlendFlags = 0; bf.SourceConstantAlpha = 255; bf.AlphaFormat = AC_SRC_ALPHA;
    if(!pUpdateLayeredWindow){ HMODULE u=GetModuleHandleW(L"user32.dll"); pUpdateLayeredWindow=(PFN_UpdateLayeredWindow)GetProcAddress(u,"UpdateLayeredWindow"); }
    if(pUpdateLayeredWindow) pUpdateLayeredWindow(hwnd, screen, &dst, &sz, mem, &src, 0, &bf, ULW_ALPHA);

    if (!reuse) {
        SelectObject(mem, oldBmp);
        DeleteObject(dib);
        DeleteDC(mem);
    }
    ReleaseDC(NULL, screen);
}

static void layout_window(HWND hwnd) {
    int base = g_slim_h;
    int want = base;
    if (g_settings_open) want = g_tall_h;
    else if (g_results_count > 0) {
        if (g_results_count == 1 && wcscmp(g_results[0].kind, L"msg") == 0) {
            /* bigger panel for centered "no results" message */
            want = base + dpi(95);
        } else {
            int rows = g_results_count;
            if (rows > 8) rows = 8;
            want = base + 8 + rows * dpi(44) + 8;
        }
    }
    if (want != g_win_h) {
        g_win_h = want;
        if (hwnd) SetWindowPos(hwnd, NULL, g_base_x, g_base_y + g_cur_yoff, g_win_w, g_win_h, SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

static void reset_state(void) {
    g_input[0] = 0; g_input_len = 0; g_caret = 0; g_sel_anchor = -1;
    g_settings_open = false;
    g_scroll_x = 0;
    g_input_focused = true;
    g_caret_on = true;
    g_mouse_selecting = false;
    g_slider_dragging = false;
    g_link_hover = false;
    g_ui_hover = -1;
    g_toggle_anim[0]=g_cfg.show_recents?100:0;
    g_toggle_anim[1]=g_cfg.run_at_startup?100:0;
    g_toggle_anim[2]=g_cfg.animations_enabled?100:0;
    g_toggle_anim[3]=g_cfg.show_pins?100:0;
    g_selected = 0;
    run_search();
    g_win_h = g_slim_h;
}

static int target_alpha(void);
static int content_alpha_for_bg(int bgA) { int a = bgA + ((255 - bgA) * 55) / 100; if (a < bgA) a = bgA; if (a > 255) a = 255; return a; }
static void render(void) {
    if(!g_hwnd) return;
    int ta = target_alpha();
    int a = ta;
    if (g_visible) {
        if (g_animating && g_anim_dir != 0) a = g_cur_alpha ? g_cur_alpha : ta;
        else { a = ta; g_cur_alpha = ta; }
    }
    apply_frame(g_hwnd, a, g_visible?g_cur_yoff:0);
}

static void bump_caret(void) {
    g_caret_on = true;
    if (g_hwnd) SetTimer(g_hwnd, TIMER_CARET, 500, NULL);
}

static void show_window(HWND hwnd) {
    if (g_visible && g_anim_dir == 1) return;
    reset_state();
    layout_window(hwnd);
    g_visible = true;
    g_anim_dir = 1; g_anim_step = 0; g_animating = true;
    g_cur_alpha = 0; g_cur_yoff = -10;
    ShowWindow(hwnd, SW_SHOW);
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
    SetTimer(hwnd, TIMER_ANIM, 15, NULL);
    SetTimer(hwnd, TIMER_OUTSIDE, 120, NULL);
    SetTimer(hwnd, TIMER_CARET, 500, NULL);
    /* TIMER_LIST started on demand */
    apply_frame(hwnd, g_cur_alpha, g_cur_yoff);
}
static void finish_hide(HWND hwnd) {
    ShowWindow(hwnd, SW_HIDE);
    g_visible = false; g_animating = false; g_anim_dir = 0;
    KillTimer(hwnd, TIMER_ANIM);
    KillTimer(hwnd, TIMER_OUTSIDE);
    KillTimer(hwnd, TIMER_RAM);
    KillTimer(hwnd, TIMER_PANEL);
    KillTimer(hwnd, TIMER_CARET);
    KillTimer(hwnd, TIMER_LIST);
    KillTimer(hwnd, TIMER_SEARCH);
    KillTimer(hwnd, TIMER_REMOVE);
    KillTimer(hwnd, TIMER_RENDER);
    g_slider_dragging = false;
    g_mouse_selecting = false;
    g_scrollbar_drag = false;
    g_search_pending = false;
    g_render_pending = false;
}
static void hide_window(HWND hwnd) {
    if (!g_visible || g_anim_dir == -1) return;
    g_anim_dir = -1; g_anim_step = 0; g_animating = true;
    SetTimer(hwnd, TIMER_ANIM, 15, NULL);
}
static int target_alpha(void) { int a = (g_cfg.window_alpha * 255) / 100; if (a < 80) a = 80; if (a > 255) a = 255; return a; }
static void anim_tick(HWND hwnd) {
    if (!g_animating) { KillTimer(hwnd, TIMER_ANIM); return; }
    int ta = target_alpha();
    if (g_anim_dir == 1) {
        g_anim_step++; float t = (float)g_anim_step / (float)g_anim_steps; if (t>1.0f) t=1.0f;
        float e = 1.0f - (1.0f - t) * (1.0f - t);
        g_cur_alpha = (int)((float)ta * e); g_cur_yoff = (int)(-10.0f * (1.0f - e));
        if (g_anim_step >= g_anim_steps) { g_cur_alpha=ta; g_cur_yoff=0; g_animating=false; g_anim_dir=0; KillTimer(hwnd,TIMER_ANIM); }
        apply_frame(hwnd, g_cur_alpha, g_cur_yoff);
    } else if (g_anim_dir == -1) {
        g_anim_step++; float t = (float)g_anim_step / (float)g_anim_steps; if (t>1.0f) t=1.0f;
        float e = t * t; g_cur_alpha = (int)((float)ta * (1.0f - e)); g_cur_yoff = (int)(-8.0f * e);
        if (g_anim_step >= g_anim_steps) { apply_frame(hwnd,0,-8); finish_hide(hwnd); return; }
        apply_frame(hwnd, g_cur_alpha, g_cur_yoff);
    }
}
static void check_click_outside(HWND hwnd) {
    if (!g_visible || g_anim_dir == -1) return;
    if (g_modal_block) return;
    if (g_scrollbar_drag || g_slider_dragging || g_mouse_selecting) return; /* don't hide during drag */
    if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) {
        POINT p; GetCursorPos(&p); RECT r; GetWindowRect(hwnd, &r);
        if (!PtInRect(&r, p)) { hide_window(hwnd); }
    }
}

static void panel_anim_tick(HWND hwnd) {
    bool need = false;
    int target;
    if (g_settings_open) target = g_tall_h;
    else {
        /* results-based height */
        target = g_slim_h;
        if (g_results_count > 0) {
            int rows = g_results_count; if (rows > 8) rows = 8;
            target = g_slim_h + 8 + rows * dpi(44) + 8;
        }
    }
    int diff = target - g_win_h;
    if (diff != 0) {
        int step = diff / 3;
        if (step == 0) step = (diff > 0) ? 1 : -1;
        if (abs(diff) <= dpi(6)) g_win_h = target;
        else g_win_h += step;
        SetWindowPos(hwnd, NULL, g_base_x, g_base_y + g_cur_yoff, g_win_w, g_win_h, SWP_NOZORDER | SWP_NOACTIVATE);
        need = true;
    } else {
        g_panel_animating = false;
    }
    /* animate toggles */
    int targets[11] = { g_cfg.show_recents?100:0, g_cfg.run_at_startup?100:0, g_cfg.animations_enabled?100:0, g_cfg.show_pins?100:0, g_cfg.private_mode?100:0, g_cfg.fuzzy_search?100:0, g_cfg.calc_enabled?100:0, g_cfg.calc_degrees?100:0, g_cfg.conversions_enabled?100:0, g_cfg.currency_online?100:0, g_cfg.folder_sizes?100:0 };
    for(int i=0;i<11;i++){
        if (g_toggle_anim[i] < targets[i]) { g_toggle_anim[i] += 15; if (g_toggle_anim[i] > targets[i]) g_toggle_anim[i]=targets[i]; need=true; }
        else if (g_toggle_anim[i] > targets[i]) { g_toggle_anim[i] -= 15; if (g_toggle_anim[i] < targets[i]) g_toggle_anim[i]=targets[i]; need=true; }
    }
    int pt[8] = { g_cfg.optimize?100:0, g_cfg.opt_render_buf?100:0, g_cfg.opt_gdi_cache?100:0, g_cfg.opt_icon_io?100:0, g_cfg.opt_caret?100:0, g_cfg.opt_static_mem?100:0, g_cfg.opt_worker?100:0, g_cfg.opt_buckets?100:0 };
    for(int i=0;i<8;i++){
        if (g_perf_anim[i] < pt[i]) { g_perf_anim[i] += 15; if (g_perf_anim[i] > pt[i]) g_perf_anim[i]=pt[i]; need=true; }
        else if (g_perf_anim[i] > pt[i]) { g_perf_anim[i] -= 15; if (g_perf_anim[i] < pt[i]) g_perf_anim[i]=pt[i]; need=true; }
    }
    if (need) render();
    else { KillTimer(hwnd, TIMER_PANEL); render(); }
}

static void toggle_settings(HWND hwnd) {
    g_settings_open = !g_settings_open;
    g_panel_animating = true;
    g_panel_dir = g_settings_open ? 1 : -1;
    SetTimer(hwnd, TIMER_PANEL, 15, NULL);
    if (g_settings_open) {
        update_ram_usage();
        SetTimer(hwnd, TIMER_RAM, 1000, NULL);
        /* ensure correct height immediately (prevents stale small height) */
        g_win_h = g_tall_h;
        SetWindowPos(hwnd, NULL, g_base_x, g_base_y + g_cur_yoff, g_win_w, g_win_h, SWP_NOZORDER | SWP_NOACTIVATE);
        render();
    } else {
        KillTimer(hwnd, TIMER_RAM);
        g_link_hover = false;
        g_ui_hover = -1;
        g_slider_dragging = false;
        run_search();
        layout_window(hwnd);
        SetTimer(hwnd, TIMER_LIST, 15, NULL);
        render();
    }
}
static void open_url(const WCHAR *url) {
    HMODULE sh = LoadLibraryW(L"shell32.dll");
    typedef void* (WINAPI *PFN_ShellExecuteW)(HWND,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,int);
    if (sh) {
        PFN_ShellExecuteW p = (PFN_ShellExecuteW)GetProcAddress(sh, "ShellExecuteW");
        if (p) p(NULL, L"open", url, NULL, NULL, 1);
    }
}

static void settings_layout(int *rowY, int *rowH, int *infoY, int *sx, int *sy, int *sw, int *btnX, int *btnY, int *btnW, int *btnH) {
    int y = g_slim_h + dpi(16);
    int tabsY = y + dpi(30);
    int contentY = tabsY + dpi(34);
    *rowY = contentY;
    *rowH = dpi(24);
    /* for general tab: 11 rows; performance: master + 7 options */
    int rows = (g_settings_tab == 0) ? 11 : ((g_settings_tab == 2) ? (g_cfg.optimize ? 8 : 1) : 1);
    *infoY = *rowY + rows*(*rowH) + dpi(10);
    *sx = dpi(20) + dpi(90);
    *sy = *infoY - dpi(2);
    *sw = dpi(180);
    *btnX = g_win_w - dpi(150);
    *btnY = g_tall_h - dpi(72);
    *btnW = dpi(120);
    *btnH = dpi(28);
}

static void settings_tab_rects(RECT *rGeneral, RECT *rAppearance, RECT *rPerformance) {
    int y = g_slim_h + dpi(16);
    int tabsY = y + dpi(30);
    int x = dpi(20);
    int w1 = dpi(84); int w2 = dpi(100); int w3 = dpi(100); int h = dpi(26);
    SetRect(rGeneral, x, tabsY, x+w1, tabsY+h);
    SetRect(rAppearance, x+w1+dpi(8), tabsY, x+w1+dpi(8)+w2, tabsY+h);
    SetRect(rPerformance, x+w1+dpi(8)+w2+dpi(8), tabsY, x+w1+dpi(8)+w2+dpi(8)+w3, tabsY+h);
}

static int g_cc_old_r = 86, g_cc_old_g = 156, g_cc_old_b = 255;
static bool g_cc_live = false;
static HBRUSH g_cc_dark_brush = NULL;

static void apply_dark_titlebar(HWND h) {
    HMODULE dwm = LoadLibraryW(L"dwmapi.dll");
    if (!dwm) return;
    typedef HRESULT (WINAPI *PFN_DwmSetWindowAttribute)(HWND, DWORD, LPCVOID, DWORD);
    PFN_DwmSetWindowAttribute p = (PFN_DwmSetWindowAttribute)GetProcAddress(dwm, "DwmSetWindowAttribute");
    if (p) {
        BOOL dark = TRUE;
        p(h, 20, &dark, sizeof(dark)); /* DWMWA_USE_IMMERSIVE_DARK_MODE */
        p(h, 19, &dark, sizeof(dark)); /* pre-20H1 */
        COLORREF cap = RGB(32,34,38);
        p(h, 35, &cap, sizeof(cap)); /* DWMWA_CAPTION_COLOR */
    }
}

static void cc_apply_preview_from_dialog(HWND hdlg) {
    BOOL okR=FALSE, okG=FALSE, okB=FALSE;
    int r = (int)GetDlgItemInt(hdlg, 0x2c2, &okR, FALSE);
    int g = (int)GetDlgItemInt(hdlg, 0x2c3, &okG, FALSE);
    int b = (int)GetDlgItemInt(hdlg, 0x2c4, &okB, FALSE);
    if (!okR || !okG || !okB) return;
    if (r<0) r=0; if (r>255) r=255;
    if (g<0) g=0; if (g>255) g=255;
    if (b<0) b=0; if (b>255) b=255;
    if (r == g_cfg.accent_r && g == g_cfg.accent_g && b == g_cfg.accent_b) return;
    g_cfg.accent_r = r; g_cfg.accent_g = g; g_cfg.accent_b = b;
    g_cc_live = true;
    if (g_hwnd) { if (g_settings_open) layout_window(g_hwnd); render(); }
}

static UINT_PTR CALLBACK ColorHookProc(HWND hdlg, UINT msg, WPARAM wParam, LPARAM lParam) {
    (void)wParam; (void)lParam;
    switch (msg) {
    case WM_INITDIALOG: {
        apply_dark_titlebar(hdlg);
        /* darken controls */
        HMODULE uxt = LoadLibraryW(L"uxtheme.dll");
        if (uxt) {
            typedef HRESULT (WINAPI *PFN_SetWindowTheme)(HWND,LPCWSTR,LPCWSTR);
            PFN_SetWindowTheme pSWT = (PFN_SetWindowTheme)GetProcAddress(uxt, "SetWindowTheme");
            if (pSWT) {
                pSWT(hdlg, L"DarkModeExplorer", NULL);
                /* try common child controls */
                HWND child = GetWindow(hdlg, GW_CHILD);
                while (child) { pSWT(child, L"DarkModeExplorer", NULL); child = GetWindow(child, GW_HWNDNEXT); }
            }
        }
        if (!g_cc_dark_brush) g_cc_dark_brush = CreateSolidBrush(RGB(32,34,38));
        SetTimer(hdlg, 77, 80, NULL);
        return 0;
    }
    case WM_TIMER:
        if (wParam == 77) { cc_apply_preview_from_dialog(hdlg); return 0; }
        break;
    case WM_COMMAND:
        /* edit changes / selection changes */
        cc_apply_preview_from_dialog(hdlg);
        break;
    case WM_CTLCOLORDLG:
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORBTN:
    case WM_CTLCOLORLISTBOX: {
        HDC hdc = (HDC)wParam;
        SetTextColor(hdc, RGB(230,234,240));
        SetBkColor(hdc, RGB(32,34,38));
        if (!g_cc_dark_brush) g_cc_dark_brush = CreateSolidBrush(RGB(32,34,38));
        return (UINT_PTR)g_cc_dark_brush;
    }
    case WM_DESTROY:
        KillTimer(hdlg, 77);
        break;
    }
    return 0;
}

static int settings_accent_swatch_hit(int mx, int my) {
    /* returns swatch index 0-6, 7=custom, -1 none */
    int y = g_slim_h + dpi(16);
    int tabsY = y + dpi(30);
    int contentY = tabsY + dpi(34);
    int swY = contentY + dpi(104); /* must match drawing */
    int x0 = dpi(20);
    int sz = dpi(22); int gap = dpi(8);
    for(int i=0;i<7;i++){
        int sx = x0 + i*(sz+gap);
        if (mx>=sx && mx<=sx+sz && my>=swY && my<=swY+sz) return i;
    }
    /* custom button */
    int cxi = x0 + 7*(sz+gap);
    if (mx>=cxi && mx<=cxi+dpi(72) && my>=swY && my<=swY+sz) return 7;
    return -1;
}

static void get_accent_preset(int idx, int *r,int *g,int *b){
    const int p[7][3] = {{86,156,255},{255,120,120},{120,220,140},{255,190,90},{190,140,255},{90,210,210},{240,120,200}};
    if (idx < 0) idx=0; if (idx>6) idx=6;
    *r=p[idx][0]; *g=p[idx][1]; *b=p[idx][2];
}

static void apply_metrics(HWND hwnd) {
    int sw = GetSystemMetrics(SM_CXSCREEN);
    g_win_w = dpi(720);
    if (g_win_w > (sw * 60) / 100) g_win_w = (sw * 60) / 100;
    if (g_win_w < dpi(620)) g_win_w = dpi(620);
    g_slim_h = dpi(56);
    g_tall_h = dpi(520);
    g_base_x = (sw - g_win_w) / 2;
    /* keep y */
    if (!g_settings_open) {
        layout_window(hwnd);
    } else {
        g_win_h = g_tall_h;
        if (hwnd) SetWindowPos(hwnd, NULL, g_base_x, g_base_y + g_cur_yoff, g_win_w, g_win_h, SWP_NOZORDER | SWP_NOACTIVATE);
        render();
    }
    if (hwnd && !g_settings_open) SetWindowPos(hwnd, NULL, g_base_x, g_base_y + g_cur_yoff, g_win_w, g_win_h, SWP_NOZORDER | SWP_NOACTIVATE);
}

static void set_ui_scale_from_x(int x, int sx, int sw) {
    int v = 85 + ((x - sx) * (125 - 85)) / (sw > 0 ? sw : 1);
    if (v < 85) v = 85; if (v > 125) v = 125;
    if (v != g_cfg.ui_scale) { g_cfg.ui_scale = v; config_save(); apply_metrics(g_hwnd); }
}

static void handle_char(WPARAM wParam) {
    WCHAR ch = (WCHAR)wParam;
    if (ch < 32) return; /* control chars handled in KEYDOWN */
    if (g_input_len >= 1023) return;
    push_undo();
    if (has_sel()) delete_sel();
    memmove(g_input + g_caret + 1, g_input + g_caret, sizeof(WCHAR) * (g_input_len - g_caret + 1));
    g_input[g_caret] = ch;
    g_caret++;
    g_input_len++;
    g_input[g_input_len] = 0;
    g_input_focused = true;
    bump_caret();
    ensure_caret_visible();
    schedule_search();
    render();
}

static void hotkey_to_string(UINT mod, UINT vk, WCHAR *out, int cap) {
    out[0]=0;
    if (mod & MOD_CONTROL) lstrcatW(out, L"Ctrl+");
    if (mod & MOD_ALT) lstrcatW(out, L"Alt+");
    if (mod & MOD_SHIFT) lstrcatW(out, L"Shift+");
    if (mod & MOD_WIN) lstrcatW(out, L"Win+");
    WCHAR key[32]; key[0]=0;
    if (vk >= 'A' && vk <= 'Z') { key[0]=(WCHAR)vk; key[1]=0; }
    else if (vk >= '0' && vk <= '9') { key[0]=(WCHAR)vk; key[1]=0; }
    else if (vk == VK_SPACE) lstrcpynW(key,L"Space",32);
    else if (vk == VK_TAB) lstrcpynW(key,L"Tab",32);
    else if (vk == VK_RETURN) lstrcpynW(key,L"Enter",32);
    else if (vk == VK_ESCAPE) lstrcpynW(key,L"Esc",32);
    else if (vk >= VK_F1 && vk <= VK_F24) wsprintfW(key,L"F%d",(int)(vk - VK_F1 + 1));
    else wsprintfW(key,L"VK_%u",(unsigned)vk);
    lstrcatW(out, key);
    (void)cap;
}

static void apply_hotkey(HWND hwnd) {
    UnregisterHotKey(hwnd, HOTKEY_ID);
    RegisterHotKey(hwnd, HOTKEY_ID, g_cfg.hotkey_mod, g_cfg.hotkey_vk);
}

static void load_icons_async(void) { /* icons are loaded lazily/on-demand; no-op */ }

static void handle_keydown(HWND hwnd, WPARAM wParam) {
    bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    bool alt = (GetKeyState(VK_MENU) & 0x8000) != 0;
    bool winKey = ((GetKeyState(VK_LWIN) & 0x8000) != 0) || ((GetKeyState(VK_RWIN) & 0x8000) != 0);
    if (g_hotkey_capture) {
        if (wParam == VK_ESCAPE) { g_hotkey_capture = false; render(); return; }
        if (wParam == VK_CONTROL || wParam == VK_SHIFT || wParam == VK_MENU || wParam == VK_LWIN || wParam == VK_RWIN) return;
        UINT mod = 0;
        if (ctrl) mod |= MOD_CONTROL;
        if (alt) mod |= MOD_ALT;
        if (shift) mod |= MOD_SHIFT;
        if (winKey) mod |= MOD_WIN;
        if (mod == 0) mod = MOD_ALT; /* require modifier for global hotkey */
        g_cfg.hotkey_mod = mod;
        g_cfg.hotkey_vk = (UINT)wParam;
        g_hotkey_capture = false;
        config_save();
        apply_hotkey(hwnd);
        render();
        return;
    }

    switch (wParam) {
    case VK_ESCAPE:
        if (g_settings_open) { toggle_settings(hwnd); }
        else hide_window(hwnd);
        return;
    case VK_RETURN:
        if (g_results_count > 0 && g_selected >= 0 && g_selected < g_results_count) {
            if (wcscmp(g_results[g_selected].kind, L"msg")==0) return;
            if (wcscmp(g_results[g_selected].kind, L"term")==0) { run_cmdline(g_results[g_selected].path); if(!is_private_mode_active()) recents_add(g_results[g_selected].path, g_results[g_selected].path, L"term"); hide_window(hwnd); }
            else execute_result(hwnd, &g_results[g_selected]);
        }
        return;
    case VK_TAB: {
        if (g_results_count > 0 && g_selected >= 0 && g_selected < g_results_count) {
            Result *r = &g_results[g_selected];
            if (wcscmp(r->kind, L"msg") != 0) {
                WCHAR name[1024]; lstrcpynW(name, r->name, 1024);
                /* if it is a filter suggestion with a path command, use that */
                if (wcscmp(r->kind, L"filter")==0 && (r->path[0]==L'/' || r->path[0]==L'@')) {
                    lstrcpynW(name, r->path, 1024);
                }
                /* completion: continue/complete name in input */
                WCHAR cur[1024]; lstrcpynW(cur, g_input, 1024);
                int curLen = lstrlenW(cur);
                bool isPrefix = false;
                if (curLen > 0 && curLen <= lstrlenW(name)) {
                    isPrefix = true;
                    for (int ci=0; ci<curLen; ci++) {
                        WCHAR a=cur[ci], b=name[ci];
                        if (a>='A'&&a<='Z') a=(WCHAR)(a-'A'+'a');
                        if (b>='A'&&b<='Z') b=(WCHAR)(b-'A'+'a');
                        if (a!=b) { isPrefix=false; break; }
                    }
                }
                if (isPrefix) lstrcpynW(g_input, name, 1024);
                else lstrcpynW(g_input, name, 1024);
                g_input_len = lstrlenW(g_input);
                g_caret = g_input_len;
                g_sel_anchor = -1;
                g_input_focused = true;
                bump_caret();
                ensure_caret_visible();
                schedule_search();
                render();
            }
        }
        return;
    }
    case VK_UP:
        if (g_results_count > 0) {
            g_selected--; if (g_selected < 0) g_selected = g_results_count-1;
            int rowH=dpi(44); int maxRows=(g_win_h-g_slim_h-dpi(10))/rowH; if(maxRows<1) maxRows=1;
            if (g_selected < (int)g_scroll_target) g_scroll_target = (float)g_selected;
            if (g_selected >= (int)g_scroll_target + maxRows) g_scroll_target = (float)(g_selected - maxRows + 1);
            g_scroll_row = (int)(g_scroll_target+0.5f);
            SetTimer(hwnd, TIMER_LIST, 16, NULL);
            request_render(hwnd);
        }
        return;
    case VK_DOWN:
        if (g_results_count > 0) {
            g_selected++; if (g_selected >= g_results_count) g_selected = 0;
            int rowH=dpi(44); int maxRows=(g_win_h-g_slim_h-dpi(10))/rowH; if(maxRows<1) maxRows=1;
            if (g_selected < (int)g_scroll_target) g_scroll_target = (float)g_selected;
            if (g_selected >= (int)g_scroll_target + maxRows) g_scroll_target = (float)(g_selected - maxRows + 1);
            g_scroll_row = (int)(g_scroll_target+0.5f);
            SetTimer(hwnd, TIMER_LIST, 16, NULL);
            request_render(hwnd);
        }
        return;
    case VK_BACK:
        if (has_sel()) { push_undo(); delete_sel(); g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render(); return; }
        if (g_caret > 0) {
            push_undo();
            memmove(g_input + g_caret - 1, g_input + g_caret, sizeof(WCHAR) * (g_input_len - g_caret + 1));
            g_caret--; g_input_len--; g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render();
        }
        return;
    case VK_DELETE:
        if (has_sel()) { push_undo(); delete_sel(); g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render(); return; }
        if (g_caret < g_input_len) {
            push_undo();
            memmove(g_input + g_caret, g_input + g_caret + 1, sizeof(WCHAR) * (g_input_len - g_caret));
            g_input_len--; g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render();
        }
        return;
    case VK_LEFT:
        ensure_sel(shift);
        if (g_caret > 0) g_caret--;
        if (!shift) clear_sel();
        g_input_focused=true; bump_caret(); ensure_caret_visible(); render(); return;
    case VK_RIGHT:
        ensure_sel(shift);
        if (g_caret < g_input_len) g_caret++;
        if (!shift) clear_sel();
        g_input_focused=true; bump_caret(); ensure_caret_visible(); render(); return;
    case VK_HOME:
        ensure_sel(shift); g_caret = 0; if (!shift) clear_sel(); g_input_focused=true; bump_caret(); ensure_caret_visible(); render(); return;
    case VK_END:
        ensure_sel(shift); g_caret = g_input_len; if (!shift) clear_sel(); g_input_focused=true; bump_caret(); ensure_caret_visible(); render(); return;
    case 'A':
        if (ctrl) { select_all(); g_input_focused=true; bump_caret(); render(); return; }
        break;
    case 'C':
        if (ctrl) { copy_sel(); return; }
        break;
    case 'X':
        if (ctrl) { cut_sel(); g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render(); return; }
        break;
    case 'V':
        if (ctrl) { paste_clip(); g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render(); return; }
        break;
    case 'Z':
        if (ctrl) { do_undo(); g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render(); return; }
        break;
    case 'Y':
        if (ctrl) { do_redo(); g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render(); return; }
        break;
    }
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        g_hwnd = hwnd;
        tray_add(hwnd);
        load_icons_async();
        start_file_watcher();
        SetTimer(hwnd, TIMER_WATCH, 1500, NULL);
        start_clipboard_listener(hwnd);
        RegisterHotKey(hwnd, HOTKEY_ID, g_cfg.hotkey_mod, g_cfg.hotkey_vk);
        return 0;
    case WM_HOTKEY:
        if ((int)wParam == HOTKEY_ID) {
            if (g_visible) hide_window(hwnd); else show_window(hwnd);
        }
        return 0;
    case WM_SHOW_INSTANCE:
        /* Another launch happened while we are already running. */
        if (!g_visible) show_window(hwnd);
        else { SetForegroundWindow(hwnd); SetFocus(hwnd); }
        return 0;
    case 0x031D: /* WM_CLIPBOARDUPDATE */
        clip_capture();
        return 0;
    case WM_TIMER:
        if (wParam == TIMER_WATCH) {
            if (g_file_watch_dirty && !g_indexing) {
                DWORD now = GetTickCount();
                if (now - g_file_watch_last > 2000) { g_file_watch_dirty = false; start_index_async(); }
            }
        }
        else if (wParam == TIMER_ANIM) anim_tick(hwnd);
        else if (wParam == TIMER_OUTSIDE) check_click_outside(hwnd);
        else if (wParam == TIMER_CARET) {
            if (g_visible && g_input_focused) {
                if (g_cfg.optimize && g_cfg.opt_caret) {
                    g_caret_on = true; /* steady caret: no idle full-window redraw */
                } else {
                    g_caret_on = !g_caret_on; render();
                }
            }
        }
        else if (wParam == TIMER_PANEL) { panel_anim_tick(hwnd); }
        else if (wParam == TIMER_RAM) { if (g_visible && g_settings_open) { update_ram_usage(); render(); } }
        else if (wParam == TIMER_SEARCH) {
            KillTimer(hwnd, TIMER_SEARCH);
            if (g_search_pending) {
                g_search_pending = false;
                start_search_worker();
            }
        }
        else if (wParam == TIMER_RENDER) {
            KillTimer(hwnd, TIMER_RENDER);
            if (g_render_pending) { g_render_pending = false; render(); }
        }
        else if (wParam == TIMER_LIST) {
            bool need=false;
            if (g_list_anim < 100) { g_list_anim += 12; if (g_list_anim>100) g_list_anim=100; need=true; }
            /* smooth scroll toward target */
            if (!g_scrollbar_drag) {
                float targetScroll = g_scroll_target;
                /* clamp target */
                int rowHc = dpi(44);
                int maxRowsC = (g_win_h - g_slim_h - dpi(10)) / rowHc; if (maxRowsC < 1) maxRowsC = 1;
                int maxScrollC = g_results_count - maxRowsC; if (maxScrollC < 0) maxScrollC = 0;
                if (targetScroll < 0) targetScroll = 0;
                if (targetScroll > (float)maxScrollC) targetScroll = (float)maxScrollC;
                g_scroll_target = targetScroll;
                float diff = targetScroll - g_scroll_anim;
                if (diff > 0.0005f || diff < -0.0005f) {
                    float step = diff * 0.28f;
                    if (step > -0.01f && step < 0.01f) step = (diff > 0) ? 0.01f : -0.01f;
                    if ((diff > 0 && step > diff) || (diff < 0 && step < diff)) step = diff;
                    g_scroll_anim += step;
                    need = true;
                } else {
                    g_scroll_anim = targetScroll;
                }
                g_scroll_row = (int)(g_scroll_anim + 0.5f);
                if (g_scroll_row < 0) g_scroll_row = 0;
                if (g_scroll_row > maxScrollC) g_scroll_row = maxScrollC;
            } else {
                g_scroll_target = g_scroll_anim;
                g_scroll_row = (int)(g_scroll_anim + 0.5f);
                need = true;
            }
            /* per-item enter/remove animations */
            int maxVis = 8;
            int barHh = g_slim_h;
            int rowHh = dpi(44);
            float viewTop = (float)(barHh + dpi(6)) - (float)dpi(200);
            float viewBot = (float)(barHh + dpi(6) + maxVis*rowHh) + (float)dpi(200);
            for (int i=0;i<g_results_count;i++) {
                /* skip animation work for items far outside visible range */
                float iy = (float)(barHh + dpi(6)) + ((float)i - g_scroll_anim) * (float)rowHh;
                bool farOff = (iy + rowHh < viewTop || iy > viewBot);
                if (g_results[i].removing) {
                    if (farOff) { g_results[i].remove_anim = 100; need=true; }
                    else { g_results[i].remove_anim += 8 + (i==0?2:0); need=true; }
                    if (g_results[i].remove_anim >= 100) {
                        /* remove item */
                        for (int j=i;j<g_results_count-1;j++) g_results[j]=g_results[j+1];
                        g_results_count--; i--; need=true;
                        if (g_scroll_row > 0 && g_scroll_row > g_results_count-1) g_scroll_row = g_results_count-1;
                        if (g_scroll_row < 0) g_scroll_row = 0;
                        g_scroll_target = (float)g_scroll_row;
                        if (g_selected >= g_results_count) g_selected = g_results_count-1;
                        if (g_selected < 0) g_selected = 0;
                        layout_window(hwnd);
                        continue;
                    }
                    need=true;
                } else if (g_results[i].enter_anim < 100) {
                    if (farOff) { g_results[i].enter_anim = 100; need=true; }
                    else {
                        int step = 10 - (i > 6 ? 3 : (i > 3 ? 2 : (i > 1 ? 1 : 0)));
                        if (step < 6) step = 6;
                        g_results[i].enter_anim += step;
                        need=true;
                    }
                    if (g_results[i].enter_anim > 100) g_results[i].enter_anim = 100;
                }
            }
            if (g_results_count == 0) { g_scroll_row=0; g_scroll_anim=0; g_scroll_target=0; }
            if (need) {
                render();
                SetTimer(hwnd, TIMER_LIST, 16, NULL);
            } else {
                KillTimer(hwnd, TIMER_LIST);
            }
        }
        else if (wParam == TIMER_REMOVE) {
            if (g_remove_idx >= 0) {
                g_remove_anim += 4; /* 0..100 */
                if (g_remove_anim >= 100) {
                    int idx = g_remove_idx;
                    WCHAR pathW[MAX_PATH]; pathW[0]=0;
                    if (idx >=0 && idx < g_results_count) lstrcpynW(pathW, g_results[idx].path, MAX_PATH);
                    g_remove_idx = -1; g_remove_anim = 0; g_remove_phase = 0;
                    KillTimer(hwnd, TIMER_REMOVE);
                    if (pathW[0]) {
                        recents_remove_path(pathW);
                        /* remove from visible results without triggering reveal animation */
                        if (idx >=0 && idx < g_results_count) {
                            for (int i=idx;i<g_results_count-1;i++) g_results[i]=g_results[i+1];
                            g_results_count--;
                            if (g_selected >= g_results_count) g_selected = g_results_count-1;
                            if (g_selected < 0) g_selected = 0;
                            if (g_scroll_row > 0 && g_scroll_row > g_results_count-1) g_scroll_row = g_results_count-1;
                            if (g_scroll_row < 0) g_scroll_row = 0;
                        }
                        g_list_anim = 100;
                        g_scroll_anim = (float)g_scroll_row;
                        layout_window(hwnd);
                    }
                    render();
                    return 0;
                }
                render();
            } else { KillTimer(hwnd, TIMER_REMOVE); }
        }
        return 0;
    case WM_TRAY:
        if (lParam == WM_RBUTTONUP || lParam == WM_CONTEXTMENU) { tray_menu(hwnd); return 0; }
        if (lParam == WM_LBUTTONDBLCLK || lParam == WM_LBUTTONUP) { if (g_visible) hide_window(hwnd); else show_window(hwnd); return 0; }
        return 0;
    case WM_ICON_READY:
        if (g_visible) request_render(hwnd);
        return 0;
    case WM_SEARCH_DONE: {
        Result buf[MAX_RESULTS]; int n=0; bool showing=false; DWORD seq=0;
        if (g_search_cs_init) EnterCriticalSection(&g_search_cs);
        n = g_search_pending_count; if (n>MAX_RESULTS) n=MAX_RESULTS;
        for(int i=0;i<n;i++) buf[i]=g_search_pending_results[i];
        showing = g_search_pending_showing_recents;
        seq = g_search_pending_seq;
        if (g_search_cs_init) LeaveCriticalSection(&g_search_cs);
        /* apply only latest */
        if (seq != g_search_seq) return 0;
        apply_search_results(buf, n, showing);
        layout_window(hwnd);
        render();
        return 0;
    }
    case WM_RBUTTONUP: {
        int x = (short)LOWORD(lParam);
        int y = (short)HIWORD(lParam);
        if (y < g_slim_h) {
            POINT p; GetCursorPos(&p);
            HMENU m = CreatePopupMenu();
            AppendMenuW(m, MF_STRING, ID_CTX_UNDO, L"Undo\tCtrl+Z");
            AppendMenuW(m, MF_STRING, ID_CTX_REDO, L"Redo\tCtrl+Y");
            AppendMenuW(m, MF_SEPARATOR, 0, NULL);
            AppendMenuW(m, MF_STRING, ID_CTX_CUT, L"Cut\tCtrl+X");
            AppendMenuW(m, MF_STRING, ID_CTX_COPY, L"Copy\tCtrl+C");
            AppendMenuW(m, MF_STRING, ID_CTX_PASTE, L"Paste\tCtrl+V");
            AppendMenuW(m, MF_SEPARATOR, 0, NULL);
            AppendMenuW(m, MF_STRING, ID_CTX_SELECTALL, L"Select All\tCtrl+A");
            if (!has_sel()) { EnableMenuItem(m, ID_CTX_CUT, MF_GRAYED); EnableMenuItem(m, ID_CTX_COPY, MF_GRAYED); }
            if (g_undo_n <= 0) EnableMenuItem(m, ID_CTX_UNDO, MF_GRAYED);
            if (g_redo_n <= 0) EnableMenuItem(m, ID_CTX_REDO, MF_GRAYED);
            SetForegroundWindow(hwnd);
            TrackPopupMenu(m, TPM_RIGHTBUTTON | TPM_TOPALIGN | TPM_LEFTALIGN, p.x, p.y, 0, hwnd, NULL);
            DestroyMenu(m);
            return 0;
        }
        if (!g_settings_open) {
            int idx = result_row_at(y);
            if (idx >= 0 && idx < g_results_count && result_is_actionable_for_ctx(&g_results[idx])) {
                g_ctx_result = idx;
                g_ctx_from_recents = g_showing_recents;
                g_selected = idx;
                render();
                POINT p; GetCursorPos(&p);
                HMENU m = CreatePopupMenu();
                AppendMenuW(m, MF_STRING, ID_CTX_OPEN_LOC, L"Open file location");
                AppendMenuW(m, MF_STRING, ID_CTX_COPY_PATH, L"Copy as path");
                AppendMenuW(m, MF_STRING, ID_CTX_RUN_ADMIN, L"Run as administrator");
                AppendMenuW(m, MF_SEPARATOR, 0, NULL);
                bool pinned = g_results[idx].pinned || (recent_index_by_path(g_results[idx].path) >= 0 && g_recents[recent_index_by_path(g_results[idx].path)].pinned);
                AppendMenuW(m, MF_STRING, pinned ? ID_CTX_UNPIN : ID_CTX_PIN, pinned ? L"Unpin" : L"Pin to recents");
                if (g_ctx_from_recents || is_recent_path(g_results[idx].path)) {
                    AppendMenuW(m, MF_STRING, ID_CTX_REMOVE_RECENT, L"Remove from recents");
                }
                SetForegroundWindow(hwnd);
                TrackPopupMenu(m, TPM_RIGHTBUTTON | TPM_TOPALIGN | TPM_LEFTALIGN, p.x, p.y, 0, hwnd, NULL);
                DestroyMenu(m);
                return 0;
            }
        }
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == ID_TRAY_SHOW) { if (g_visible) hide_window(hwnd); else show_window(hwnd); }
        else if (LOWORD(wParam) == ID_TRAY_SETTINGS) { if (!g_visible) show_window(hwnd); if (!g_settings_open) toggle_settings(hwnd); }
        else if (LOWORD(wParam) == ID_TRAY_REFRESH) { start_index_async(); if (g_visible) { run_search(); render(); } }
        else if (LOWORD(wParam) == ID_TRAY_EXIT) { DestroyWindow(hwnd); }
        else if (LOWORD(wParam) == ID_CTX_CUT) { cut_sel(); g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render(); }
        else if (LOWORD(wParam) == ID_CTX_COPY) { copy_sel(); }
        else if (LOWORD(wParam) == ID_CTX_PASTE) { paste_clip(); g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render(); }
        else if (LOWORD(wParam) == ID_CTX_SELECTALL) { select_all(); g_input_focused=true; bump_caret(); render(); }
        else if (LOWORD(wParam) == ID_CTX_UNDO) { do_undo(); g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render(); }
        else if (LOWORD(wParam) == ID_CTX_REDO) { do_redo(); g_input_focused=true; bump_caret(); ensure_caret_visible(); schedule_search(); render(); }
        else if (LOWORD(wParam) == ID_CTX_OPEN_LOC) {
            if (g_ctx_result >=0 && g_ctx_result < g_results_count) {
                Result *r=&g_results[g_ctx_result];
                /* open explorer selecting file */
                WCHAR args[MAX_PATH+16]; wsprintfW(args, L"/select,\"%s\"", r->path);
                ShellExecuteW(NULL, L"open", L"explorer.exe", args, NULL, SW_SHOWNORMAL);
            }
        }
        else if (LOWORD(wParam) == ID_CTX_COPY_PATH) {
            if (g_ctx_result >=0 && g_ctx_result < g_results_count) copy_text_clipboard(g_results[g_ctx_result].path);
        }
        else if (LOWORD(wParam) == ID_CTX_RUN_ADMIN) {
            if (g_ctx_result >=0 && g_ctx_result < g_results_count) {
                Result *r=&g_results[g_ctx_result];
                if (r && wcscmp(r->kind,L"msg")!=0 && wcscmp(r->kind,L"web")!=0) {
                    ShellExecuteW(NULL, L"runas", r->path, NULL, NULL, SW_SHOWNORMAL);
                    if (!is_private_mode_active()) recents_add(r->name, r->path, r->kind);
                    hide_window(hwnd);
                }
            }
        }
        else if (LOWORD(wParam) == ID_CTX_PIN) {
            if (g_ctx_result >=0 && g_ctx_result < g_results_count) {
                Result *r=&g_results[g_ctx_result];
                /* ensure in recents then pin */
                if (!is_recent_path(r->path)) recents_add(r->name, r->path, r->kind);
                recents_set_pinned(r->path, true);
                schedule_search(); render();
            }
        }
        else if (LOWORD(wParam) == ID_CTX_UNPIN) {
            if (g_ctx_result >=0 && g_ctx_result < g_results_count) {
                Result *r=&g_results[g_ctx_result];
                recents_set_pinned(r->path, false);
                schedule_search(); render();
            }
        }
        else if (LOWORD(wParam) == ID_CTX_REMOVE_RECENT) {
            if (g_ctx_result >=0 && g_ctx_result < g_results_count) {
                Result *r=&g_results[g_ctx_result];
                recents_remove_path(r->path);
                r->removing = true;
                r->remove_anim = 1;
                SetTimer(hwnd, TIMER_LIST, 15, NULL);
            }
        }
        return 0;
    case WM_LBUTTONDOWN: {
        int x = (short)LOWORD(lParam);
        int y = (short)HIWORD(lParam);
        SetFocus(hwnd);
        /* settings button area */
        int gearCx = g_win_w - dpi(28);
        int gearCy = g_slim_h/2;
        int gr = dpi(18);
        if (x >= gearCx-gr && x <= gearCx+gr && y >= gearCy-gr && y <= gearCy+gr) {
            g_input_focused = false;
            g_caret_on = false;
            toggle_settings(hwnd);
            return 0;
        }
        if (y < g_slim_h) {
            /* place caret by mouse x */
            g_input_focused = true;
            int textLeft = dpi(60);
            ensure_caret_visible();
            int rel = (x - textLeft) + g_scroll_x;
            if (rel < 0) rel = 0;
            int idx = caret_index_from_x(rel);

            DWORD now = GetTickCount();
            int dx = x - g_last_click_x; if (dx < 0) dx = -dx;
            int dy = y - g_last_click_y; if (dy < 0) dy = -dy;
            if ((now - g_last_click_ms) <= (DWORD)GetDoubleClickTime() && dx < 6 && dy < 6) g_click_count++;
            else g_click_count = 1;
            g_last_click_ms = now; g_last_click_x = x; g_last_click_y = y;

            bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            if (!shift && g_click_count == 2) {
                select_word_at(idx);
                g_mouse_selecting = false;
            } else if (!shift && g_click_count >= 3) {
                select_all();
                g_click_count = 3;
                g_mouse_selecting = false;
            } else if (shift) {
                if (g_sel_anchor < 0) g_sel_anchor = g_caret;
                g_caret = idx;
                g_mouse_selecting = true;
                SetCapture(hwnd);
            } else {
                g_caret = idx;
                g_sel_anchor = idx;
                g_mouse_selecting = true;
                SetCapture(hwnd);
            }
            bump_caret();
            ensure_caret_visible();
            render();
        } else {
            /* click in settings panel area - unfocus input caret */
            g_input_focused = false;
            g_caret_on = false;
            if (g_settings_open) {
                int rowY,rowH,infoY,sx,sy,sw,btnX,btnY,btnW,btnH;
                settings_layout(&rowY,&rowH,&infoY,&sx,&sy,&sw,&btnX,&btnY,&btnW,&btnH);
                /* tabs */
                RECT rGen,rApp,rPerf; settings_tab_rects(&rGen,&rApp,&rPerf);
                if (x >= rGen.left && x <= rGen.right && y >= rGen.top && y <= rGen.bottom) { g_settings_tab = 0; render(); return 0; }
                if (x >= rApp.left && x <= rApp.right && y >= rApp.top && y <= rApp.bottom) { g_settings_tab = 1; render(); return 0; }
                if (x >= rPerf.left && x <= rPerf.right && y >= rPerf.top && y <= rPerf.bottom) { g_settings_tab = 2; render(); return 0; }

                if (g_settings_tab == 0) {
                    /* toggle rows */
                    for (int i=0;i<11;i++) {
                        int ry = rowY + i*rowH;
                        if (y >= ry && y < ry + rowH) {
                            if (i==0) g_cfg.show_recents = !g_cfg.show_recents;
                            if (i==1) { g_cfg.run_at_startup = !g_cfg.run_at_startup; apply_startup_setting(); }
                            if (i==2) g_cfg.animations_enabled = !g_cfg.animations_enabled;
                            if (i==3) g_cfg.show_pins = !g_cfg.show_pins;
                            if (i==4) g_cfg.private_mode = !g_cfg.private_mode;
                            if (i==5) g_cfg.fuzzy_search = !g_cfg.fuzzy_search;
                            if (i==6) g_cfg.calc_enabled = !g_cfg.calc_enabled;
                            if (i==7) g_cfg.calc_degrees = !g_cfg.calc_degrees;
                            if (i==8) g_cfg.conversions_enabled = !g_cfg.conversions_enabled;
                            if (i==9) { g_cfg.currency_online = !g_cfg.currency_online; if (g_cfg.currency_online) trigger_currency_fetch(); }
                            if (i==10) g_cfg.folder_sizes = !g_cfg.folder_sizes;
                            config_save();
                            SetTimer(hwnd, TIMER_PANEL, 15, NULL);
                            run_search(); layout_window(hwnd);
                            render();
                            return 0;
                        }
                    }
                    /* clear recents button */
                    int crX = dpi(20); int crY = rowY + 11*rowH + dpi(2); int crW = dpi(110); int crH = dpi(28);
                    if (x >= crX && x <= crX+crW && y >= crY && y < crY+crH) {
                        g_recents_count = 0; recents_save(); schedule_search(); render(); return 0;
                    }
                    /* hotkey capture button */
                    int hkX = crX + crW + dpi(12); int hkY = crY; int hkW = dpi(210); int hkH = dpi(28);
                    if (x >= hkX && x <= hkX+hkW && y >= hkY && y <= hkY+hkH) {
                        g_hotkey_capture = !g_hotkey_capture;
                        render(); return 0;
                    }
                } else if (g_settings_tab == 1) {
                    /* Appearance tab */
                    /* slider */
                    int sxx = dpi(20) + dpi(90); int syy = rowY + dpi(7); int sww = dpi(220);
                    if (x >= sxx - dpi(6) && x <= sxx + sww + dpi(6) && y >= syy - dpi(10) && y <= syy + dpi(18)) {
                        g_slider_dragging = true; g_slider_dragging_opacity = false;
                        SetCapture(hwnd);
                        int v = 85 + ((x - sxx) * (125 - 85)) / (sww > 0 ? sww : 1);
                        if (v < 85) v = 85; if (v > 125) v = 125;
                        if (v != g_cfg.ui_scale) { g_cfg.ui_scale = v; config_save(); apply_metrics(g_hwnd); }
                        render();
                        return 0;
                    }
                    /* opacity slider */
                    {
                        int osx2 = dpi(20) + dpi(90); int osy2 = rowY + dpi(34) + dpi(7); int osw2 = dpi(220);
                        if (x >= osx2 - dpi(6) && x <= osx2 + osw2 + dpi(6) && y >= osy2 - dpi(10) && y <= osy2 + dpi(18)) {
                            g_slider_dragging = true; g_slider_dragging_opacity = true;
                            SetCapture(hwnd);
                            int v2 = 40 + ((x - osx2) * (100 - 40)) / (osw2 > 0 ? osw2 : 1);
                            if (v2 < 40) v2 = 40; if (v2 > 100) v2 = 100;
                            if (v2 != g_cfg.window_alpha) { g_cfg.window_alpha = v2; config_save(); }
                            render();
                            return 0;
                        }
                    }
                    /* accent swatches */
                    int swHit = settings_accent_swatch_hit(x,y);
                    if (swHit >= 0 && swHit < 7) {
                        get_accent_preset(swHit, &g_cfg.accent_r, &g_cfg.accent_g, &g_cfg.accent_b);
                        config_save(); render(); return 0;
                    }
                    if (swHit == 7) {
                        /* custom color via ChooseColorW (dark + realtime preview) */
                        {
                            typedef struct { DWORD lStructSize; HWND hwndOwner; HWND hInstance; COLORREF rgbResult; COLORREF* lpCustColors; DWORD Flags; LPARAM lCustData; UINT_PTR (CALLBACK* lpfnHook)(HWND,UINT,WPARAM,LPARAM); LPCWSTR lpTemplateName; } MYCHOOSECOLORW;
                            typedef BOOL (WINAPI *PFN_ChooseColorW)(MYCHOOSECOLORW*);
                            HMODULE cd = LoadLibraryW(L"comdlg32.dll");
                            PFN_ChooseColorW pCC = cd ? (PFN_ChooseColorW)GetProcAddress(cd, "ChooseColorW") : NULL;
                            static COLORREF cust[16] = {0x00569CFF,0x00787878,0x0088DD55,0x00FFB45A,0x00FF88C8,0x00DDDD66,0x00FF88AA,0x00AAAAAA,0,0,0,0,0,0,0,0};
                            if (pCC) {
                                g_cc_old_r = g_cfg.accent_r; g_cc_old_g = g_cfg.accent_g; g_cc_old_b = g_cfg.accent_b;
                                g_cc_live = false;
                                MYCHOOSECOLORW cc; ZeroMemory(&cc,sizeof(cc));
                                cc.lStructSize = sizeof(cc);
                                cc.hwndOwner = hwnd;
                                cc.rgbResult = RGB(g_cfg.accent_r,g_cfg.accent_g,g_cfg.accent_b);
                                cc.lpCustColors = cust;
                                cc.Flags = 0x00000001 /*CC_RGBINIT*/ | 0x00000002 /*CC_FULLOPEN*/ | 0x00000010 /*CC_ENABLEHOOK*/;
                                cc.lpfnHook = ColorHookProc;
                                g_modal_block = true;
                                BOOL ok = pCC(&cc);
                                g_modal_block = false;
                                if (ok) {
                                    g_cfg.accent_r = GetRValue(cc.rgbResult);
                                    g_cfg.accent_g = GetGValue(cc.rgbResult);
                                    g_cfg.accent_b = GetBValue(cc.rgbResult);
                                    config_save();
                                } else {
                                    /* cancel: restore */
                                    g_cfg.accent_r = g_cc_old_r; g_cfg.accent_g = g_cc_old_g; g_cfg.accent_b = g_cc_old_b;
                                }
                                g_cc_live = false;
                                if (g_visible) {
                                    ShowWindow(hwnd, SW_SHOW);
                                    SetForegroundWindow(hwnd);
                                    render();
                                }
                            }
                        }
                        return 0;
                    }

                    /* provider / clear cache buttons */
                    {
                        int swY = rowY + dpi(104); /* must match drawing */
                        int pbtnX = dpi(20) + dpi(100); int pbtnY = swY + dpi(56); int pbtnW = dpi(120); int pbtnH = dpi(28);
                        int cbtnX = pbtnX + pbtnW + dpi(12); int cbtnY = pbtnY; int cbtnW = dpi(120); int cbtnH = dpi(28);
                        if (x >= pbtnX && x <= pbtnX+pbtnW && y >= pbtnY && y <= pbtnY+pbtnH) {
                            g_cfg.search_provider = (g_cfg.search_provider + 1) % 4;
                            config_save(); render(); return 0;
                        }
                        if (x >= cbtnX && x <= cbtnX+cbtnW && y >= cbtnY && y <= cbtnY+cbtnH) {
                            /* clear icon memory cache + disk cache file */
                            for (int i=0;i<g_svg_cache_count;i++) { if (g_svg_cache[i].bmp) DeleteObject(g_svg_cache[i].bmp); g_svg_cache[i].bmp=NULL; }
                            g_svg_cache_count = 0;
                            for (int i=0;i<ICON_CACHE_MAX;i++) { if (g_icon_cache[i].icon) DestroyIcon(g_icon_cache[i].icon); g_icon_cache[i].icon=NULL; g_icon_cache[i].path[0]=0; g_icon_cache[i].tick=0; }
                            g_icon_cache_count = 0;
                            icon_pack_close();
                            g_icon_disk_count = 0; g_icon_disk_loaded = true;
                            WCHAR pth[MAX_PATH]; get_cache_file_path(pth, MAX_PATH);
                            if (!DeleteFileW(pth)) {
                                /* file still open by a loader: truncate it to an empty VIC3 pack */
                                HANDLE hf = CreateFileW(pth, GENERIC_WRITE, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
                                if (hf != INVALID_HANDLE_VALUE) { DWORD wr=0; WriteFile(hf, "VIC3", 4, &wr, NULL); CloseHandle(hf); }
                            }
                            g_icon_use_seq = 1;
                            render(); return 0;
                        }
                    }
                } else {
                    /* Performance tab */
                    if (y >= rowY && y < rowY + rowH) {
                        g_cfg.optimize = !g_cfg.optimize;
                        config_save();
                        SetTimer(hwnd, TIMER_PANEL, 15, NULL);
                        render(); return 0;
                    }
                    if (g_cfg.optimize) {
                        for (int i=1;i<8;i++) {
                            int ry = rowY + i*rowH;
                            if (y >= ry && y < ry + rowH) {
                                if (i==1) g_cfg.opt_render_buf = !g_cfg.opt_render_buf;
                                if (i==2) g_cfg.opt_gdi_cache = !g_cfg.opt_gdi_cache;
                                if (i==3) { g_cfg.opt_icon_io = !g_cfg.opt_icon_io; if (!g_cfg.opt_icon_io) icon_pack_close(); }
                                if (i==4) g_cfg.opt_caret = !g_cfg.opt_caret;
                                if (i==5) g_cfg.opt_static_mem = !g_cfg.opt_static_mem;
                                if (i==6) g_cfg.opt_worker = !g_cfg.opt_worker;
                                if (i==7) g_cfg.opt_buckets = !g_cfg.opt_buckets;
                                config_save();
                                SetTimer(hwnd, TIMER_PANEL, 15, NULL);
                                run_search(); render(); return 0;
                            }
                        }
                    }
                }

                /* reset button */
                if (x >= btnX && x <= btnX+btnW && y >= btnY && y < btnY+btnH) {
                    g_cfg.show_recents = true; g_cfg.run_at_startup=false; g_cfg.animations_enabled=true; g_cfg.show_pins=true; g_cfg.private_mode=false; g_cfg.ui_scale=100;
                    g_cfg.accent_r=86; g_cfg.accent_g=156; g_cfg.accent_b=255;
                    g_cfg.optimize=false; g_cfg.opt_render_buf=false; g_cfg.opt_gdi_cache=false; g_cfg.opt_icon_io=false;
                    g_cfg.opt_caret=false; g_cfg.opt_static_mem=false; g_cfg.opt_worker=false; g_cfg.opt_buckets=false;
                    icon_pack_close();
                    apply_startup_setting();
                    config_save();
                    apply_metrics(hwnd);
                    SetTimer(hwnd, TIMER_PANEL, 15, NULL);
                    run_search(); layout_window(hwnd);
                    render();
                    return 0;
                }
                /* link */
                if (!IsRectEmpty(&g_link_rect) && x >= g_link_rect.left && x <= g_link_rect.right && y >= g_link_rect.top && y <= g_link_rect.bottom) {
                    open_url(L"https://github.com/v0idlash");
                    render();
                    return 0;
                }
            } else if (g_results_count > 0) {
                /* scrollbar drag/click */
                if (g_scrollbar_visible) {
                    POINT pt = {x,y};
                    if (PtInRect(&g_scrollbar_thumb, pt)) {
                        g_scrollbar_drag = true;
                        g_scrollbar_drag_y = y;
                        g_scrollbar_drag_start_anim = g_scroll_anim;
                        SetCapture(hwnd);
                        return 0;
                    }
                    if (PtInRect(&g_scrollbar_track, pt)) {
                        int rowH2 = dpi(44);
                        int maxRows2 = (g_win_h - g_slim_h - dpi(10)) / rowH2; if (maxRows2 < 1) maxRows2 = 1;
                        int maxScroll2 = g_results_count - maxRows2; if (maxScroll2 < 0) maxScroll2 = 0;
                        int trackH = g_scrollbar_track.bottom - g_scrollbar_track.top;
                        int thumbH = g_scrollbar_thumb.bottom - g_scrollbar_thumb.top;
                        int travel = trackH - thumbH; if (travel < 1) travel = 1;
                        float ratio = (float)(y - g_scrollbar_track.top - thumbH/2) / (float)travel;
                        if (ratio < 0) ratio = 0; if (ratio > 1) ratio = 1;
                        g_scroll_anim = ratio * (float)maxScroll2;
                        g_scroll_target = g_scroll_anim;
                        g_scroll_row = (int)(g_scroll_anim + 0.5f);
                        if (g_scroll_row < 0) g_scroll_row = 0; if (g_scroll_row > maxScroll2) g_scroll_row = maxScroll2;
                        request_render(hwnd);
                        return 0;
                    }
                }
                int rowH = dpi(44);
                int idx = g_scroll_row + (y - (g_slim_h + dpi(6))) / rowH;
                if (idx >= 0 && idx < g_results_count) {
                    if (g_showing_recents && result_close_hit(x, y, idx)) {
                        g_ctx_result = idx;
                        if (idx >=0 && idx < g_results_count) {
                            recents_remove_path(g_results[idx].path);
                            g_results[idx].removing = true;
                            g_results[idx].remove_anim = 1;
                            SetTimer(hwnd, TIMER_LIST, 15, NULL);
                        }
                        render();
                        return 0;
                    }
                    g_selected = idx;
                    if (wcscmp(g_results[g_selected].kind, L"term")==0) { run_cmdline(g_results[g_selected].path); recents_add(g_results[g_selected].path, g_results[g_selected].path, L"term"); hide_window(hwnd); }
                    else execute_result(hwnd, &g_results[g_selected]);
                    return 0;
                }
            }
            render();
        }
        return 0;
    }
    case WM_MOUSEMOVE: {
        int x = (short)LOWORD(lParam);
        int y = (short)HIWORD(lParam);
        if (g_scrollbar_drag && (wParam & MK_LBUTTON)) {
            int rowH2 = dpi(44);
            int maxRows2 = (g_win_h - g_slim_h - dpi(10)) / rowH2; if (maxRows2 < 1) maxRows2 = 1;
            int maxScroll2 = g_results_count - maxRows2; if (maxScroll2 < 0) maxScroll2 = 0;
            int trackH = g_scrollbar_track.bottom - g_scrollbar_track.top;
            int thumbH = g_scrollbar_thumb.bottom - g_scrollbar_thumb.top;
            int travel = trackH - thumbH; if (travel < 1) travel = 1;
            float deltaRows = ((float)(y - g_scrollbar_drag_y) / (float)travel) * (float)maxScroll2;
            g_scroll_anim = g_scrollbar_drag_start_anim + deltaRows;
            if (g_scroll_anim < 0) g_scroll_anim = 0;
            if (g_scroll_anim > (float)maxScroll2) g_scroll_anim = (float)maxScroll2;
            g_scroll_target = g_scroll_anim;
            g_scroll_row = (int)(g_scroll_anim + 0.5f);
            if (g_scroll_row < 0) g_scroll_row = 0; if (g_scroll_row > maxScroll2) g_scroll_row = maxScroll2;
            request_render(hwnd);
            return 0;
        }
        if (g_mouse_selecting && (wParam & MK_LBUTTON)) {
            int textLeft = dpi(60);
            int rel = (x - textLeft) + g_scroll_x;
            if (rel < 0) rel = 0;
            g_caret = caret_index_from_x(rel);
            ensure_caret_visible();
            bump_caret();
            render();
            return 0;
        }
        if (g_slider_dragging && (wParam & MK_LBUTTON)) {
            int rowY,rowH,infoY,sx,sy,sw,btnX,btnY,btnW,btnH;
            settings_layout(&rowY,&rowH,&infoY,&sx,&sy,&sw,&btnX,&btnY,&btnW,&btnH);
            if (g_slider_dragging_opacity) {
                int osx2 = dpi(20) + dpi(90); int osw2 = dpi(220);
                int v2 = 40 + ((x - osx2) * (100 - 40)) / (osw2 > 0 ? osw2 : 1);
                if (v2 < 40) v2 = 40; if (v2 > 100) v2 = 100;
                if (v2 != g_cfg.window_alpha) { g_cfg.window_alpha = v2; config_save(); }
            } else {
                int sxx = dpi(20) + dpi(90); int sww = (g_settings_tab==1)?dpi(220):sw;
                int v = 85 + ((x - sxx) * (125 - 85)) / (sww > 0 ? sww : 1);
                if (v < 85) v = 85; if (v > 125) v = 125;
                if (v != g_cfg.ui_scale) { g_cfg.ui_scale = v; config_save(); apply_metrics(g_hwnd); }
            }
            render();
            return 0;
        }
        /* hover states */
        bool linkHover = (!IsRectEmpty(&g_link_rect) && x >= g_link_rect.left && x <= g_link_rect.right && y >= g_link_rect.top && y <= g_link_rect.bottom);
        int newHover = 0;
        if (g_settings_open) {
            int rowY,rowH,infoY,sx,sy,sw,btnX,btnY,btnW,btnH;
            settings_layout(&rowY,&rowH,&infoY,&sx,&sy,&sw,&btnX,&btnY,&btnW,&btnH);
            if (x >= btnX && x <= btnX+btnW && y >= btnY && y < btnY+btnH) newHover = 1;
            if (g_settings_tab == 0) {
                int crX = dpi(20); int crY = rowY + 9*rowH + dpi(10); int crW = dpi(110); int crH = dpi(28);
                if (x >= crX && x <= crX+crW && y >= crY && y < crY+crH) newHover = 2;
                int hkX = crX + crW + dpi(12); int hkY = crY; int hkW = dpi(210); int hkH = dpi(28);
                if (x >= hkX && x <= hkX+hkW && y >= hkY && y <= hkY+hkH) newHover = 5;
            } else {
                int swY = rowY + dpi(104);
                int pbtnX = dpi(20) + dpi(100); int pbtnY = swY + dpi(56); int pbtnW = dpi(120); int pbtnH = dpi(28);
                int cbtnX = pbtnX + pbtnW + dpi(12); int cbtnY = pbtnY; int cbtnW = dpi(120); int cbtnH = dpi(28);
                if (x >= pbtnX && x <= pbtnX+pbtnW && y >= pbtnY && y <= pbtnY+pbtnH) newHover = 3;
                if (x >= cbtnX && x <= cbtnX+cbtnW && y >= cbtnY && y <= cbtnY+cbtnH) newHover = 4;
            }
        }
        int newHoverResult = -1;
        int newHoverClose = -1;
        if (!g_settings_open && g_results_count > 0 && y >= g_slim_h) {
            int idx = result_row_at(y);
            if (idx >= 0) {
                newHoverResult = idx;
                if (g_showing_recents && result_close_hit(x,y,idx)) newHoverClose = idx;
            }
        }
        if (linkHover != g_link_hover || newHover != g_ui_hover || newHoverResult != g_hover_result || newHoverClose != g_hover_close) {
            g_link_hover = linkHover;
            g_ui_hover = newHover;
            g_hover_result = newHoverResult;
            g_hover_close = newHoverClose;
            request_render(hwnd);
        }
        /* update cursor */
        return 0;
    }
    case WM_LBUTTONUP:
        if (g_scrollbar_drag) {
            g_scrollbar_drag = false;
            ReleaseCapture();
            render();
        }
        if (g_mouse_selecting) {
            g_mouse_selecting = false;
            ReleaseCapture();
            if (g_sel_anchor == g_caret) g_sel_anchor = -1;
            g_input_focused = true;
            bump_caret();
            render();
        }
        if (g_slider_dragging) {
            g_slider_dragging = false;
            ReleaseCapture();
            config_save();
            render();
        }
        return 0;
    case WM_MOUSELEAVE:
        if (g_scrollbar_drag || g_slider_dragging || g_mouse_selecting) return 0;
        if (g_hover_result != -1 || g_hover_close != -1 || g_ui_hover != 0 || g_link_hover) {
            g_hover_result = -1; g_hover_close = -1; g_ui_hover = 0; g_link_hover = false;
            request_render(hwnd);
        }
        return 0;
    case WM_MOUSEWHEEL: {
        int delta = GET_WHEEL_DELTA_WPARAM(wParam);
        if (g_results_count > 0 && !g_settings_open) {
            int rowH = dpi(44);
            int maxRows = (g_win_h - g_slim_h - dpi(10)) / rowH; if (maxRows < 1) maxRows = 1;
            int maxScroll = g_results_count - maxRows; if (maxScroll < 0) maxScroll = 0;
            /* smooth fractional scroll */
            float step = ((float)delta / 120.0f) * 2.0f; /* 2 rows per notch */
            g_scroll_target -= step;
            if (g_scroll_target < 0) g_scroll_target = 0;
            if (g_scroll_target > (float)maxScroll) g_scroll_target = (float)maxScroll;
            g_scroll_row = (int)(g_scroll_target + 0.5f);
            SetTimer(hwnd, TIMER_LIST, 16, NULL);
        }
        return 0;
    }
    case WM_CHAR:
        handle_char(wParam);
        return 0;
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        handle_keydown(hwnd, wParam);
        return 0;
    case WM_ACTIVATE:
        if (LOWORD(wParam) == WA_INACTIVE && g_visible && g_anim_dir != -1 && !g_modal_block) {
            hide_window(hwnd);
        }
        return 0;
    case WM_DESTROY:
        stop_clipboard_listener(hwnd);
        tray_remove();
        UnregisterHotKey(hwnd, HOTKEY_ID);
        PostQuitMessage(0);
        return 0;
    case WM_SETCURSOR: {
        POINT p; GetCursorPos(&p); ScreenToClient(hwnd, &p);
        /* link hover */
        if (g_settings_open && !IsRectEmpty(&g_link_rect) && p.x >= g_link_rect.left && p.x <= g_link_rect.right && p.y >= g_link_rect.top && p.y <= g_link_rect.bottom) {
            SetCursor(LoadCursorW(NULL, MAKEINTRESOURCEW(32649))); /* IDC_HAND */
            return TRUE;
        }
        int textLeft = dpi(60);
        int textRight = g_win_w - dpi(58);
        int top = dpi(10);
        int bot = g_slim_h - dpi(10);
        if (p.y >= top && p.y < bot && p.x >= textLeft && p.x < textRight) {
            SetCursor(LoadCursorW(NULL, MAKEINTRESOURCEW(32513))); /* IDC_IBEAM */
            return TRUE;
        }
        if (p.y >= 0 && p.y < g_win_h) { SetCursor(LoadCursorW(NULL, MAKEINTRESOURCEW(32512))); return TRUE; }
        break;
    }
    case WM_NCHITTEST:
        return HTCLIENT;
    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

static void enable_dark_menus(void) {
    HMODULE uxtheme = LoadLibraryW(L"uxtheme.dll");
    if (!uxtheme) return;
    typedef int (WINAPI *PFN_SetPreferredAppMode)(int);
    typedef void (WINAPI *PFN_FlushMenuThemes)(void);
    /* ordinal 135 = SetPreferredAppMode, 136 = FlushMenuThemes (Win10 1903+) */
    PFN_SetPreferredAppMode SetPreferredAppMode = (PFN_SetPreferredAppMode)GetProcAddress(uxtheme, (LPCSTR)135);
    PFN_FlushMenuThemes FlushMenuThemes = (PFN_FlushMenuThemes)GetProcAddress(uxtheme, (LPCSTR)136);
    if (SetPreferredAppMode) SetPreferredAppMode(2); /* ForceDark */
    if (FlushMenuThemes) FlushMenuThemes();
}

static void load_icon(void) {
    /* Embedded SVG: no assets folder needed at runtime. */
    g_icon_large = svg_to_hicon(svg_icon_app(), 256);
    g_icon       = svg_to_hicon(svg_icon_app(), 32);
    g_icon_small = svg_to_hicon(svg_icon_app(), 16);
    if (!g_icon) g_icon = g_icon_large;
    if (!g_icon_small) g_icon_small = g_icon;
    /* Last-resort fallback for very old systems: the shipped .ico, if present. */
    if (!g_icon) g_icon = (HICON)LoadImageW(NULL, L"assets\\icon.ico", IMAGE_ICON, 32, 32, LR_LOADFROMFILE);
    if (!g_icon_large) g_icon_large = g_icon;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmdLine, int nShowCmd) {
    (void)hPrev; (void)lpCmdLine; (void)nShowCmd;

    /* Single instance: if another copy is already running, ask it to show and quit. */
    HANDLE hSingleInstance = CreateMutexW(NULL, FALSE, L"Local\\v0idrun_single_instance");
    if (hSingleInstance && GetLastError() == ERROR_ALREADY_EXISTS) {
        for (int i = 0; i < 40; i++) {
            HWND existing = FindWindowW(APP_CLASS, NULL);
            if (existing) { PostMessageW(existing, WM_SHOW_INSTANCE, 0, 0); break; }
            Sleep(50);
        }
        return 0;
    }

    enable_dpi();
    enable_dark_menus();
    g_dpi = get_dpi_sys();
    InitializeCriticalSection(&g_icon_cs);
    g_icon_cs_init = true;
    InitializeCriticalSection(&g_search_cs);
    g_search_cs_init = true;
    InitializeCriticalSection(&g_index_cs);
    g_index_cs_init = true;
    config_load();
    index_storage_init();
    if (g_cfg.currency_online) trigger_currency_fetch();
    recents_load();
    index_cache_load();
    g_toggle_anim[0]=g_cfg.show_recents?100:0;
    g_toggle_anim[1]=g_cfg.run_at_startup?100:0;
    g_toggle_anim[2]=g_cfg.animations_enabled?100:0;
    g_toggle_anim[3]=g_cfg.show_pins?100:0;
    g_toggle_anim[4]=g_cfg.private_mode?100:0;
    g_toggle_anim[5]=g_cfg.fuzzy_search?100:0;
    g_toggle_anim[6]=g_cfg.calc_enabled?100:0;
    g_toggle_anim[7]=g_cfg.calc_degrees?100:0;
    g_toggle_anim[8]=g_cfg.conversions_enabled?100:0;
    g_toggle_anim[9]=g_cfg.currency_online?100:0;
    g_toggle_anim[10]=g_cfg.folder_sizes?100:0;
    g_perf_anim[0]=g_cfg.optimize?100:0;
    g_perf_anim[1]=g_cfg.opt_render_buf?100:0;
    g_perf_anim[2]=g_cfg.opt_gdi_cache?100:0;
    g_perf_anim[3]=g_cfg.opt_icon_io?100:0;
    g_perf_anim[4]=g_cfg.opt_caret?100:0;
    g_perf_anim[5]=g_cfg.opt_static_mem?100:0;
    g_perf_anim[6]=g_cfg.opt_worker?100:0;
    g_perf_anim[7]=g_cfg.opt_buckets?100:0;
    load_icon();
    start_index_async();

    int sw = GetSystemMetrics(SM_CXSCREEN);
    g_win_w = dpi(720);
    if (g_win_w > (sw * 60) / 100) g_win_w = (sw * 60) / 100;
    if (g_win_w < dpi(620)) g_win_w = dpi(620);
    g_slim_h = dpi(56);
    g_tall_h = dpi(520);
    g_win_h = g_slim_h;
    g_base_x = (sw - g_win_w) / 2;
    g_base_y = dpi(120);

    WNDCLASSEXW wc; ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hIcon = g_icon_large ? g_icon_large : g_icon;
    wc.hCursor = LoadCursorW(NULL, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = APP_CLASS;
    wc.hIconSm = g_icon_small ? g_icon_small : g_icon;
    RegisterClassExW(&wc);

    g_hwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_LAYERED,
        APP_CLASS, L"v0idrun",
        WS_POPUP,
        g_base_x, g_base_y, g_win_w, g_win_h,
        NULL, NULL, hInst, NULL);
    if (!g_hwnd) return 1;

    apply_frame(g_hwnd, 0, -10);
    ShowWindow(g_hwnd, SW_HIDE);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}