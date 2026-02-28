/*
 * ████████╗██████╗  ██████╗██╗  ██╗ ██████╗ ██████╗ ██████╗ ███████╗
 * ╚══██╔══╝╚════██╗██╔════╝██║  ██║██╔════╝██╔═══██╗██╔══██╗██╔════╝
 *    ██║    █████╔╝██║     ███████║██║     ██║   ██║██████╔╝█████╗
 *    ██║   ██╔═══╝ ██║     ██╔══██║██║     ██║   ██║██╔══██╗██╔══╝
 *    ██║   ███████╗╚██████╗██║  ██║╚██████╗╚██████╔╝██║  ██║███████╗
 *    ╚═╝   ╚══════╝ ╚═════╝╚═╝  ╚═╝ ╚═════╝ ╚═════╝ ╚═╝  ╚═╝╚══════╝
 *
 *  TECHCORE HUB  Shadow Terminal  v7.0  –  Windows Native C
 *
 *  Compile:
 *    gcc techcorehub.c techcorehub_res.o -o techcorehub.exe -lpsapi -lshell32 -O2
 *        -Wno-deprecated-declarations -Wno-unknown-pragmas
 *
 * ── NEW IN v6.0 ──────────────────────────────────────────────────────
 *  search <query>                  → Google (default engine)
 *  search @<engine> <query>        → any engine alias
 *  search <domain.com> <query>     → SEARCH WITHIN a specific domain
 *  visit <domain>                  → open domain in browser
 *  ai <model>                      → open AI model homepage
 *  ai <model> <query>              → open AI AND pre-fill query via URL
 *  ailist                          → browse all AI models
 *  engines                         → list search engine aliases
 *  bookmark add <name> <url>       → save a bookmark
 *  bookmark list                   → show all bookmarks
 *  bookmark go <name>              → open bookmark in browser
 *  history                         → show command history
 * ─────────────────────────────────────────────────────────────────────
 */

#define _WIN32_WINNT 0x0600
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <direct.h>
#include <cpuid.h>

/* ═══════════════════════════════════════════════════════════════════
   ANSI / VT
   ═══════════════════════════════════════════════════════════════════ */
static void enable_vt(void){
    HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD m=0; GetConsoleMode(h,&m);
    SetConsoleMode(h,m|ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    SetConsoleOutputCP(CP_UTF8);
}

/* ═══════════════════════════════════════════════════════════════════
   THEMES
   ═══════════════════════════════════════════════════════════════════ */
typedef struct{
    const char *name,*prompt,*text,*accent,*dim,*rain,*err,*ok,*hi;
} Theme;

static Theme themes[]={
/*   name      prompt                 text                   accent                 dim                    rain                   err                    ok                     hi(highlight) */
{"MATRIX",  "\033[38;2;0;255;135m", "\033[38;2;160;255;200m","\033[38;2;0;230;120m", "\033[38;2;40;80;60m", "\033[38;2;0;180;80m",  "\033[38;2;255;70;70m", "\033[38;2;0;255;100m","\033[38;2;255;255;100m"},
{"CRIMSON", "\033[38;2;255;60;100m","\033[38;2;255;190;210m","\033[38;2;220;70;110m","\033[38;2;60;20;30m", "\033[38;2;180;40;70m", "\033[38;2;255;220;80m","\033[38;2;255;140;160m","\033[38;2;255;255;120m"},
{"CYAN",    "\033[38;2;0;220;255m", "\033[38;2;180;245;255m","\033[38;2;70;200;240m","\033[38;2;10;40;55m", "\033[38;2;0;160;200m", "\033[38;2;255;80;80m", "\033[38;2;0;255;200m", "\033[38;2;255;240;80m"},
{"VOID",    "\033[38;2;210;190;255m","\033[38;2;240;235;255m","\033[38;2;170;150;255m","\033[38;2;12;8;25m","\033[38;2;90;75;160m", "\033[38;2;255;100;100m","\033[38;2;180;255;200m","\033[38;2;255;220;100m"},
{"AMBER",   "\033[38;2;255;185;40m","\033[38;2;255;235;140m","\033[38;2;240;200;55m","\033[38;2;50;30;8m",  "\033[38;2;200;130;15m","\033[38;2;255;80;80m", "\033[38;2;255;225;60m","\033[38;2;120;255;180m"},
{"BLOOD",   "\033[38;2;220;30;60m", "\033[38;2;255;160;160m","\033[38;2;180;20;40m", "\033[38;2;40;5;10m",  "\033[38;2;140;20;35m", "\033[38;2;255;200;60m","\033[38;2;255;80;100m","\033[38;2;255;255;140m"},
{"ICE",     "\033[38;2;180;230;255m","\033[38;2;230;248;255m","\033[38;2;140;210;250m","\033[38;2;5;15;30m","\033[38;2;80;150;200m", "\033[38;2;255;100;120m","\033[38;2;160;255;230m","\033[38;2;255;255;200m"},
};
#define NUM_THEMES 7

static int g_theme=0;
#define T themes[g_theme]

static void col(const char*c){printf("%s",c);}
static void rst(void){printf("\033[0m");}
static void clr(void){printf("\033[2J\033[H");}

/* ═══════════════════════════════════════════════════════════════════
   LOGO
   ═══════════════════════════════════════════════════════════════════ */
static const char*LOGO[]={
"",
"  ████████╗███████╗ ██████╗██╗  ██╗ ██████╗ ██████╗ ██████╗     ██╗  ██╗██╗   ██╗██████╗ ",
"     ██║   ██╔════╝██╔════╝██║  ██║██╔════╝██╔═══██╗██╔══██╗    ██║  ██║██║   ██║██╔══██╗",
"     ██║   █████╗  ██║     ███████║██║     ██║   ██║██████╔╝    ███████║██║   ██║██████╔╝ ",
"     ██║   ██╔══╝  ██║     ██╔══██║██║     ██║   ██║██╔══██╗    ██╔══██║██║   ██║██╔══██╗ ",
"     ██║   ███████╗╚██████╗██║  ██║╚██████╗╚██████╔╝██║  ██║    ██║  ██║╚██████╔╝██████╔╝ ",
"     ╚═╝   ╚══════╝ ╚═════╝╚═╝  ╚═╝ ╚═════╝ ╚═════╝ ╚═╝  ╚═╝    ╚═╝  ╚═╝ ╚═════╝ ╚═════╝  ",
"",
NULL
};

static void draw_logo(void){
    col(T.accent);
    for(int i=0;LOGO[i];i++){printf("%s\n",LOGO[i]);Sleep(18);}
    col(T.dim);
    printf("  -----------------------------------------------------------------------\n");
    col(T.hi);
    printf("         [ TECHCORE HUB  |  SHADOW TERMINAL  |  WEB + AI + CMD + FS ]\n");
    col(T.dim);
    printf("  -----------------------------------------------------------------------\n");
    rst(); printf("\n");
}

/* ═══════════════════════════════════════════════════════════════════
   RAIN
   ═══════════════════════════════════════════════════════════════════ */
static void print_rain(void){
    const char*ch="01+-*/=.:;~@#$%^&()[]{}<>?|\\/ABCDEFabcdef";
    int n=(int)strlen(ch);
    col(T.rain);
    for(int i=0;i<72;i++){
        if(rand()%9==0)printf("  ");
        else printf("%c ",ch[rand()%n]);
    }
    printf("\n"); rst();
}

/* ═══════════════════════════════════════════════════════════════════
   HEADER
   ═══════════════════════════════════════════════════════════════════ */
static void draw_header(void){
    char cwd[512]; _getcwd(cwd,sizeof cwd);
    /* clock */
    time_t t=time(NULL); struct tm*tm=localtime(&t);
    char clk[32]; strftime(clk,sizeof clk,"%H:%M:%S",tm);

    col(T.accent);
    printf("  \xe2\x95\x94");for(int i=0;i<74;i++)printf("\xe2\x95\x90");printf("\xe2\x95\x97\n");
    printf("  \xe2\x95\x91");
    col(T.hi);     printf("  \xe2\x96\x88\xe2\x96\x88 TECHCORE HUB  |  SHADOW TERMINAL  |  WEB+AI+FS+PROC  \xe2\x96\x88\xe2\x96\x88");
    col(T.accent); printf("  \xe2\x95\x91\n");
    printf("  \xe2\x95\xa0");for(int i=0;i<74;i++)printf("\xe2\x95\x90");printf("\xe2\x95\xa3\n");
    col(T.text);
    printf("  \xe2\x95\x91  ");col(T.dim);printf("cwd:   ");col(T.text);
    printf("%-58s",cwd);col(T.accent);printf("  \xe2\x95\x91\n");
    printf("  \xe2\x95\x91  ");col(T.dim);printf("theme: ");col(T.text);
    printf("%-12s",T.name);col(T.dim);printf("  clock: ");col(T.text);
    printf("%-38s",clk);col(T.accent);printf("  \xe2\x95\x91\n");
    printf("  \xe2\x95\x9a");for(int i=0;i<74;i++)printf("\xe2\x95\x90");printf("\xe2\x95\x9d\n");
    rst(); printf("\n");
}

/* ═══════════════════════════════════════════════════════════════════
   HISTORY
   ═══════════════════════════════════════════════════════════════════ */
#define HIST_MAX 64
static char g_hist[HIST_MAX][512];
static int  g_hist_count=0;

static void hist_push(const char*line){
    if(g_hist_count<HIST_MAX){strncpy(g_hist[g_hist_count++],line,511);}
    else{
        for(int i=0;i<HIST_MAX-1;i++)strcpy(g_hist[i],g_hist[i+1]);
        strncpy(g_hist[HIST_MAX-1],line,511);
    }
}

static void cmd_history(void){
    col(T.accent);
    printf("\n  \xe2\x95\x94\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90  COMMAND HISTORY  \xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x97\n");
    rst();
    for(int i=0;i<g_hist_count;i++){
        col(T.dim);  printf("  %3d  ",i+1);
        col(T.text); printf("%s\n",g_hist[i]);
        rst();
    }
    col(T.accent);
    printf("  \xe2\x95\x9a\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x9d\n\n");
    rst();
}

/* ═══════════════════════════════════════════════════════════════════
   BOOKMARKS
   ═══════════════════════════════════════════════════════════════════ */
#define BM_MAX 32
typedef struct{char name[64];char url[512];} Bookmark;
static Bookmark g_bm[BM_MAX];
static int g_bm_count=0;

static void bm_save(void){
    FILE*f=fopen("t3chcore_bookmarks.dat","w");
    if(!f)return;
    for(int i=0;i<g_bm_count;i++) fprintf(f,"%s|%s\n",g_bm[i].name,g_bm[i].url);
    fclose(f);
}
static void bm_load(void){
    FILE*f=fopen("t3chcore_bookmarks.dat","r");
    if(!f)return;
    char line[600];
    while(fgets(line,sizeof line,f)&&g_bm_count<BM_MAX){
        line[strcspn(line,"\n")]='\0';
        char*p=strchr(line,'|');
        if(!p)continue;
        *p='\0';
        strncpy(g_bm[g_bm_count].name,  line,  63);
        strncpy(g_bm[g_bm_count].url,   p+1,  511);
        g_bm_count++;
    }
    fclose(f);
}

static void open_url(const char*url);  /* forward decl */

static void cmd_bookmark(const char*arg){
    char sub[32]="",name[64]="",url[512]="";
    sscanf(arg,"%31s %63s %511[^\n]",sub,name,url);
    for(char*p=sub;*p;p++)*p=tolower(*p);

    if(!*sub||strcmp(sub,"list")==0){
        col(T.accent);
        printf("\n  \xe2\x95\x94\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90  BOOKMARKS  \xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x97\n");
        rst();
        if(g_bm_count==0){col(T.dim);printf("  (no bookmarks)\n");rst();}
        for(int i=0;i<g_bm_count;i++){
            col(T.hi);   printf("  %-16s",g_bm[i].name);
            col(T.dim);  printf("%s\n",g_bm[i].url); rst();
        }
        col(T.accent);
        printf("  \xe2\x95\x9a\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x9d\n\n");
        rst();
    }
    else if(strcmp(sub,"add")==0){
        if(!*name||!*url){col(T.err);printf("  [!] bookmark add <name> <url>\n");rst();return;}
        if(g_bm_count>=BM_MAX){col(T.err);printf("  [!] Bookmark list full\n");rst();return;}
        strncpy(g_bm[g_bm_count].name,name,63);
        strncpy(g_bm[g_bm_count].url, url, 511);
        g_bm_count++;
        bm_save();
        col(T.ok);printf("  [+] Saved: %s -> %s\n",name,url);rst();
    }
    else if(strcmp(sub,"go")==0){
        if(!*name){col(T.err);printf("  [!] bookmark go <name>\n");rst();return;}
        int found=0;
        for(int i=0;i<g_bm_count;i++){
            if(strcmp(g_bm[i].name,name)==0){open_url(g_bm[i].url);
                col(T.ok);printf("  [+] Opening: %s\n",g_bm[i].url);rst();found=1;break;}
        }
        if(!found){col(T.err);printf("  [!] Not found: %s\n",name);rst();}
    }
    else if(strcmp(sub,"del")==0){
        int found=0;
        for(int i=0;i<g_bm_count;i++){
            if(strcmp(g_bm[i].name,name)==0){
                for(int j=i;j<g_bm_count-1;j++)g_bm[j]=g_bm[j+1];
                g_bm_count--;bm_save();
                col(T.ok);printf("  [-] Deleted: %s\n",name);rst();found=1;break;
            }
        }
        if(!found){col(T.err);printf("  [!] Not found: %s\n",name);rst();}
    }
    else{col(T.err);printf("  [!] bookmark list|add|go|del\n");rst();}
}

/* ═══════════════════════════════════════════════════════════════════
   URL ENGINE
   ═══════════════════════════════════════════════════════════════════ */
static void url_encode(const char*src,char*dst,int dstsz){
    int j=0;
    for(int i=0;src[i]&&j<dstsz-4;i++){
        unsigned char c=(unsigned char)src[i];
        if(isalnum(c)||c=='-'||c=='_'||c=='.'||c=='~')dst[j++]=c;
        else if(c==' ')dst[j++]='+';
        else j+=snprintf(dst+j,dstsz-j,"%%%02X",c);
    }
    dst[j]='\0';
}

static void open_url(const char*url){
    ShellExecuteA(NULL,"open",url,NULL,NULL,SW_SHOWNORMAL);
}

/* ── animated signal panel ───────────────────────────────────────── */
static void launch_panel(const char*title,const char*subtitle,const char*url){
    col(T.accent);
    printf("\n  \xe2\x95\x94");for(int i=0;i<66;i++)printf("\xe2\x95\x90");printf("\xe2\x95\x97\n");
    printf("  \xe2\x95\x91  ");col(T.hi);   printf("%-64s",title);  col(T.accent);printf("\xe2\x95\x91\n");
    printf("  \xe2\x95\x91  ");col(T.text); printf("%-64s",subtitle);col(T.accent);printf("\xe2\x95\x91\n");
    printf("  \xe2\x95\xa0");for(int i=0;i<66;i++)printf("\xe2\x95\x90");printf("\xe2\x95\xa3\n");
    /* url line (truncated) */
    char disp[65]; strncpy(disp,url,64); disp[64]='\0';
    printf("  \xe2\x95\x91  ");col(T.dim);printf("%-64s",disp);col(T.accent);printf("\xe2\x95\x91\n");
    printf("  \xe2\x95\xa0");for(int i=0;i<66;i++)printf("\xe2\x95\x90");printf("\xe2\x95\xa3\n");
    /* progress bar */
    printf("  \xe2\x95\x91  ");col(T.ok);
    for(int i=0;i<32;i++){printf("\xe2\x96\x88");Sleep(28);fflush(stdout);}
    col(T.dim); printf("  SIGNAL DISPATCHED  ");
    col(T.ok);  printf("\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88");
    col(T.accent); printf("\xe2\x95\x91\n");
    printf("  \xe2\x95\x9a");for(int i=0;i<66;i++)printf("\xe2\x95\x90");printf("\xe2\x95\x9d\n\n");
    rst();
}

/* ═══════════════════════════════════════════════════════════════════
   SEARCH ENGINES
   ═══════════════════════════════════════════════════════════════════ */
typedef struct{const char*alias,*name,*search_url,*domain;}Engine;

/* search_url must have one %s for encoded query */
static Engine g_engines[]={
    {"google",    "Google",        "https://www.google.com/search?q=%s",                  "google.com"},
    {"bing",      "Bing",          "https://www.bing.com/search?q=%s",                    "bing.com"},
    {"ddg",       "DuckDuckGo",    "https://duckduckgo.com/?q=%s",                        "duckduckgo.com"},
    {"duckduck",  "DuckDuckGo",    "https://duckduckgo.com/?q=%s",                        "duckduckgo.com"},
    {"brave",     "Brave",         "https://search.brave.com/search?q=%s",                "brave.com"},
    {"startpage", "Startpage",     "https://www.startpage.com/search?q=%s",               "startpage.com"},
    {"yahoo",     "Yahoo",         "https://search.yahoo.com/search?p=%s",                "yahoo.com"},
    {"yandex",    "Yandex",        "https://yandex.com/search/?text=%s",                  "yandex.com"},
    {"github",    "GitHub",        "https://github.com/search?q=%s",                      "github.com"},
    {"reddit",    "Reddit",        "https://www.reddit.com/search/?q=%s",                 "reddit.com"},
    {"youtube",   "YouTube",       "https://www.youtube.com/results?search_query=%s",     "youtube.com"},
    {"yt",        "YouTube",       "https://www.youtube.com/results?search_query=%s",     "youtube.com"},
    {"maps",      "Google Maps",   "https://www.google.com/maps/search/%s",               "maps.google.com"},
    {"wiki",      "Wikipedia",     "https://en.wikipedia.org/w/index.php?search=%s",      "wikipedia.org"},
    {"wikipedia", "Wikipedia",     "https://en.wikipedia.org/w/index.php?search=%s",      "wikipedia.org"},
    {"stack",     "StackOverflow", "https://stackoverflow.com/search?q=%s",               "stackoverflow.com"},
    {"npm",       "npm",           "https://www.npmjs.com/search?q=%s",                   "npmjs.com"},
    {"pypi",      "PyPI",          "https://pypi.org/search/?q=%s",                       "pypi.org"},
    {"arxiv",     "arXiv",         "https://arxiv.org/search/?query=%s&searchtype=all",   "arxiv.org"},
    {"amazon",    "Amazon",        "https://www.amazon.com/s?k=%s",                       "amazon.com"},
    {"ebay",      "eBay",          "https://www.ebay.com/sch/i.html?_nkw=%s",             "ebay.com"},
    {"twitter",   "Twitter/X",     "https://twitter.com/search?q=%s",                     "twitter.com"},
    {"x",         "Twitter/X",     "https://twitter.com/search?q=%s",                     "twitter.com"},
    {"linkedin",  "LinkedIn",      "https://www.linkedin.com/search/results/all/?keywords=%s","linkedin.com"},
    {"devto",     "Dev.to",        "https://dev.to/search?q=%s",                          "dev.to"},
    {"medium",    "Medium",        "https://medium.com/search?q=%s",                      "medium.com"},
    {"docker",    "Docker Hub",    "https://hub.docker.com/search?q=%s",                  "hub.docker.com"},
    {NULL,NULL,NULL,NULL}
};

/* ── is_domain: does string look like a domain? (has a dot, no spaces) ── */
static int is_domain(const char*s){
    if(!s||!*s)return 0;
    const char*dot=strchr(s,'.');
    if(!dot||dot==s||!*(dot+1))return 0;
    for(const char*p=s;*p;p++) if(isspace((unsigned char)*p))return 0;
    return 1;
}

/*
 * cmd_search logic:
 *   search <query>                   → Google search
 *   search @<engine> <query>         → specific engine
 *   search <domain.com> <query>      → google "site:domain.com query"
 *   search <domain.com>              → just visit that domain
 */
static void cmd_search(const char*arg){
    if(!arg||!*arg){
        col(T.err); printf("  [!] Usage:\n");
        col(T.dim);
        printf("      search <query>               - Google search\n");
        printf("      search @<engine> <query>     - specific engine\n");
        printf("      search <domain.com> <query>  - search within domain\n");
        printf("      search <domain.com>           - visit domain\n\n");
        rst(); return;
    }

    char enc[2048],url[2600];
    char title[128],sub[128];

    /* ── @engine ── */
    if(arg[0]=='@'){
        char alias[48]=""; int i=1;
        while(arg[i]&&!isspace((unsigned char)arg[i])&&i<47)
            alias[i-1]=tolower((unsigned char)arg[i++]);
        const char*query=arg+i; while(*query==' ')query++;

        const char*efmt=NULL,*ename=NULL;
        for(int e=0;g_engines[e].alias;e++){
            if(strcmp(alias,g_engines[e].alias)==0){efmt=g_engines[e].search_url;ename=g_engines[e].name;break;}
        }
        if(!efmt){col(T.err);printf("  [!] Unknown engine '@%s'  (type 'engines')\n",alias);rst();return;}
        if(!*query){
            /* just open the domain */
            char domurl[256]; snprintf(domurl,sizeof domurl,"https://%s",g_engines[0].domain);
            snprintf(title,sizeof title,"VISIT  @%s",ename);
            snprintf(sub,  sizeof sub,  "Opening %s homepage",ename);
            launch_panel(title,sub,domurl); open_url(domurl); return;
        }
        url_encode(query,enc,sizeof enc);
        snprintf(url,sizeof url,efmt,enc);
        snprintf(title,sizeof title,"SEARCH  @%-10s  \"%s\"",alias,query);
        snprintf(sub,  sizeof sub,  "Engine: %s",ename);
        launch_panel(title,sub,url); open_url(url); return;
    }

    /* ── domain-scoped search ── */
    /* first token */
    char first[256]=""; const char*rest_ptr=arg;
    int fi=0;
    while(*rest_ptr&&!isspace((unsigned char)*rest_ptr)&&fi<255)
        first[fi++]=*rest_ptr++;
    while(*rest_ptr==' ')rest_ptr++;

    if(is_domain(first)){
        /* normalise: strip https:// http:// www. */
        char domain[256]; strncpy(domain,first,255);
        if(strncmp(domain,"https://",8)==0)memmove(domain,domain+8,strlen(domain)-7);
        else if(strncmp(domain,"http://",7)==0)memmove(domain,domain+7,strlen(domain)-6);
        if(strncmp(domain,"www.",4)==0)memmove(domain,domain+4,strlen(domain)-3);

        if(!*rest_ptr){
            /* no query – just visit */
            char domurl[512]; snprintf(domurl,sizeof domurl,"https://%s",domain);
            snprintf(title,sizeof title,"VISIT  %s",domain);
            snprintf(sub,  sizeof sub,  "Opening %s in browser",domain);
            launch_panel(title,sub,domurl); open_url(domurl); return;
        }

        /* site-restricted Google search */
        char combined[1024];
        snprintf(combined,sizeof combined,"site:%s %s",domain,rest_ptr);
        url_encode(combined,enc,sizeof enc);
        snprintf(url,sizeof url,"https://www.google.com/search?q=%s",enc);
        snprintf(title,sizeof title,"DOMAIN SEARCH  %s",domain);
        snprintf(sub,  sizeof sub,  "Query: \"%s\"",rest_ptr);
        launch_panel(title,sub,url); open_url(url); return;
    }

    /* ── plain Google search ── */
    url_encode(arg,enc,sizeof enc);
    snprintf(url,sizeof url,"https://www.google.com/search?q=%s",enc);
    snprintf(title,sizeof title,"SEARCH  Google  \"%s\"",arg);
    snprintf(sub,  sizeof sub,  "Default engine");
    launch_panel(title,sub,url); open_url(url);
}

static void cmd_engines(void){
    col(T.accent);
    printf("\n  \xe2\x95\x94\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x97\n");
    printf("  \xe2\x95\x91  %-12s  %-22s  %-4s\xe2\x95\x91\n","ALIAS","ENGINE","");
    printf("  \xe2\x95\xa0\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\xa3\n");
    int row=0;
    for(int e=0;g_engines[e].alias;e++){
        /* skip secondary aliases */
        if(strcmp(g_engines[e].alias,"duckduck")==0||strcmp(g_engines[e].alias,"yt")==0||
           strcmp(g_engines[e].alias,"wikipedia")==0||strcmp(g_engines[e].alias,"x")==0)continue;
        col(row%2==0?T.text:T.dim);
        printf("  \xe2\x95\x91  @%-11s  %-22s  \xe2\x95\x91\n",g_engines[e].alias,g_engines[e].name);
        rst(); row++;
    }
    col(T.accent);
    printf("  \xe2\x95\x9a\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x9d\n\n");
    col(T.dim);
    printf("  Tip: search @<alias> <query>   or   search <domain.com> <query>\n\n");
    rst();
}

/* ═══════════════════════════════════════════════════════════════════
   VISIT
   ═══════════════════════════════════════════════════════════════════ */
static void cmd_visit(const char*domain){
    if(!domain||!*domain){col(T.err);printf("  [!] visit <domain>  e.g.  visit github.com\n");rst();return;}
    char url[1024];
    if(strncmp(domain,"http://",7)==0||strncmp(domain,"https://",8)==0)
        strncpy(url,domain,sizeof url-1);
    else snprintf(url,sizeof url,"https://%s",domain);
    char title[80]; snprintf(title,sizeof title,"VISIT  %s",domain);
    launch_panel(title,"Opening in default browser",url);
    open_url(url);
}

/* ═══════════════════════════════════════════════════════════════════
   AI MODELS
   ═══════════════════════════════════════════════════════════════════ */
typedef struct{
    const char*aliases;   /* comma-separated */
    const char*label;
    const char*url;       /* homepage */
    const char*query_url; /* URL to pre-fill a query, NULL if unsupported */
    const char*maker;
    const char*cat;       /* category tag */
    const char*desc;
}AIModel;

/* query_url: use %s for encoded query, NULL = not supported */
static AIModel g_ai[]={
/* ─── TEXT / CHAT ─── */
{"claude,anthropic",      "Claude",        "https://claude.ai",
 NULL,/* Claude doesn't have a public query param */
 "Anthropic","chat",     "Frontier AI assistant"},

{"chatgpt,gpt,openai",   "ChatGPT",       "https://chat.openai.com",
 NULL,
 "OpenAI",  "chat",     "GPT-4o / o3 multi-model"},

{"o3",                    "ChatGPT o3",    "https://chat.openai.com/?model=o3",
 NULL,
 "OpenAI",  "reasoning","Advanced reasoning model"},

{"gemini,bard",           "Gemini",        "https://gemini.google.com",
 NULL,
 "Google",  "chat",     "Google flagship AI"},

{"grok,xai",              "Grok",          "https://grok.com",
 NULL,
 "xAI",     "chat",     "Elon Musk / X.com AI"},

{"mistral,lechat",        "Le Chat",       "https://chat.mistral.ai",
 NULL,
 "Mistral", "chat",     "European frontier model"},

{"meta,metaai",           "Meta AI",       "https://www.meta.ai",
 NULL,
 "Meta",    "chat",     "Meta's AI assistant"},

{"llama",                 "Llama",         "https://www.llama.com",
 NULL,
 "Meta",    "chat",     "Open-weight LLM"},

{"pi,inflection",         "Pi",            "https://pi.ai",
 NULL,
 "Inflection","chat",   "Personal AI assistant"},

{"poe",                   "Poe",           "https://poe.com",
 NULL,
 "Quora",   "multi",    "Multi-model AI chat"},

{"character,cai",         "Character.AI",  "https://character.ai",
 NULL,
 "C.AI",    "roleplay", "Roleplay AI characters"},

/* ─── SEARCH AI ─── */
{"perplexity,perp",       "Perplexity AI", "https://www.perplexity.ai",
 "https://www.perplexity.ai/search?q=%s",
 "Perplexity","search",  "AI-powered search"},

{"you",                   "You.com",       "https://you.com",
 "https://you.com/search?q=%s",
 "You.com", "search",   "AI search engine"},

{"phind",                 "Phind",         "https://www.phind.com",
 "https://www.phind.com/search?q=%s",
 "Phind",   "search",   "AI dev search"},

{"kagi",                  "Kagi AI",       "https://kagi.com",
 "https://kagi.com/search?q=%s",
 "Kagi",    "search",   "Privacy search + AI"},

{"consensus",             "Consensus",     "https://consensus.app",
 "https://consensus.app/results/?q=%s",
 "Consensus","research", "AI science search"},

{"elicit",                "Elicit",        "https://elicit.com",
 "https://elicit.com/?q=%s",
 "Elicit",  "research", "AI research tool"},

/* ─── CODING AI ─── */
{"cursor",                "Cursor",        "https://cursor.sh",
 NULL,
 "Cursor",  "coding",   "AI-first code editor"},

{"copilot,ghcopilot",     "GitHub Copilot","https://copilot.github.com",
 NULL,
 "GitHub",  "coding",   "AI coding assistant"},

{"codeium",               "Codeium",       "https://codeium.com",
 NULL,
 "Codeium", "coding",   "Free AI autocomplete"},

{"replit",                "Replit AI",     "https://replit.com",
 NULL,
 "Replit",  "coding",   "Online coding + AI"},

/* ─── IMAGE AI ─── */
{"midjourney,mj",         "Midjourney",    "https://www.midjourney.com",
 NULL,
 "Midjourney","image",  "Artistic image AI"},

{"dalle,dall-e",          "DALL-E",        "https://labs.openai.com",
 NULL,
 "OpenAI",  "image",    "AI image generation"},

{"ideogram",              "Ideogram",      "https://ideogram.ai",
 NULL,
 "Ideogram","image",    "Text-to-image AI"},

{"stability,stable",      "Stability AI",  "https://stability.ai",
 NULL,
 "Stability","image",   "Open image gen"},

{"firefly",               "Adobe Firefly", "https://firefly.adobe.com",
 NULL,
 "Adobe",   "image",    "Creative AI"},

{"canva",                 "Canva AI",      "https://www.canva.com",
 NULL,
 "Canva",   "image",    "Design + AI"},

/* ─── VIDEO / AUDIO ─── */
{"sora",                  "Sora",          "https://sora.com",
 NULL,
 "OpenAI",  "video",    "AI video generation"},

{"runway",                "Runway",        "https://runwayml.com",
 NULL,
 "Runway",  "video",    "AI video generation"},

{"heygen",                "HeyGen",        "https://www.heygen.com",
 NULL,
 "HeyGen",  "video",    "AI avatar video"},

{"elevenlabs,eleven",     "ElevenLabs",    "https://elevenlabs.io",
 NULL,
 "ElevenLabs","audio",  "AI voice synthesis"},

{"suno",                  "Suno",          "https://suno.com",
 NULL,
 "Suno",    "audio",    "AI music generation"},

{"udio",                  "Udio",          "https://www.udio.com",
 NULL,
 "Udio",    "audio",    "AI music generation"},

/* ─── PRODUCTIVITY ─── */
{"notebooklm",            "NotebookLM",    "https://notebooklm.google.com",
 NULL,
 "Google",  "research", "AI research notebook"},

{"notion",                "Notion AI",     "https://www.notion.so",
 NULL,
 "Notion",  "productivity","AI workspace"},

{"jasper",                "Jasper AI",     "https://www.jasper.ai",
 NULL,
 "Jasper",  "writing",  "Marketing copy AI"},

/* ─── OPEN / LOCAL / HUB ─── */
{"huggingface,hf",        "HuggingFace",   "https://huggingface.co",
 "https://huggingface.co/models?search=%s",
 "HuggingFace","hub",   "Open AI model hub"},

{"replicate",             "Replicate",     "https://replicate.com",
 "https://replicate.com/explore?q=%s",
 "Replicate","hub",     "Cloud AI models"},

{"ollama",                "Ollama",        "https://ollama.com",
 "https://ollama.com/search?q=%s",
 "Ollama",  "local",    "Local LLM runner"},

{"lmstudio",              "LM Studio",     "https://lmstudio.ai",
 NULL,
 "LM Studio","local",   "Local model GUI"},

{"groq",                  "Groq",          "https://groq.com",
 NULL,
 "Groq",    "infra",    "Ultra-fast inference"},

{"together",              "Together AI",   "https://www.together.ai",
 NULL,
 "Together","infra",    "Open model hosting"},

{"deepmind",              "DeepMind",      "https://deepmind.google",
 NULL,
 "Google",  "research", "AI research lab"},

{NULL,NULL,NULL,NULL,NULL,NULL,NULL}
};

static int ai_match(const char*aliases,const char*input){
    char buf[256];strncpy(buf,aliases,255);buf[255]='\0';
    char*tok=strtok(buf,",");
    while(tok){while(*tok==' ')tok++;if(strcmp(tok,input)==0)return 1;tok=strtok(NULL,",");}
    return 0;
}

static void cmd_ai(const char*arg){
    if(!arg||!*arg){
        col(T.err); printf("  [!] Usage: ai <model> [query]\n");
        col(T.dim);
        printf("      ai claude                      open Claude\n");
        printf("      ai perplexity how does TCP work  search via Perplexity\n");
        printf("      ai ollama llama3               search Ollama for llama3\n");
        printf("      Type 'ailist' to see all models.\n\n");
        rst(); return;
    }

    /* split: first token = model name, rest = optional query */
    char mname[128]=""; const char*query=arg;
    int i=0;
    while(*query&&!isspace((unsigned char)*query)&&i<127){mname[i++]=tolower((unsigned char)*query);query++;}
    while(*query==' ')query++;

    /* find model */
    for(int m=0;g_ai[m].aliases;m++){
        if(ai_match(g_ai[m].aliases,mname)){
            char title[80],sub[80],url[2600];

            if(*query && g_ai[m].query_url){
                /* model supports deep-link query */
                char enc[2048]; url_encode(query,enc,sizeof enc);
                snprintf(url,sizeof url,g_ai[m].query_url,enc);
                snprintf(title,sizeof title,"AI QUERY  %s",g_ai[m].label);
                snprintf(sub,  sizeof sub,  "\"%s\"  via %s",query,g_ai[m].maker);
            } else if(*query){
                /* model doesn't deep-link; open homepage + Google to help user */
                snprintf(url,sizeof url,"%s",g_ai[m].url);
                snprintf(title,sizeof title,"AI LAUNCH  %s",g_ai[m].label);
                snprintf(sub,  sizeof sub,  "[query: \"%s\"] – paste into chat",query);
            } else {
                snprintf(url,sizeof url,"%s",g_ai[m].url);
                snprintf(title,sizeof title,"AI LAUNCH  %s  (%s)",g_ai[m].label,g_ai[m].maker);
                snprintf(sub,  sizeof sub,  "%s  |  %s",g_ai[m].cat,g_ai[m].desc);
            }
            launch_panel(title,sub,url);

            /* if query given + model doesn't support deep-link, copy hint */
            if(*query&&!g_ai[m].query_url){
                col(T.hi);
                printf("  [*] Query to paste: \"%s\"\n\n",query);
                rst();
            }
            open_url(url);
            return;
        }
    }

    /* not found – try as domain */
    col(T.err); printf("  [!] Unknown AI: '%s'\n",mname);
    col(T.dim);  printf("  [~] Trying https://%s.ai ...\n\n",mname); rst();
    char url[256]; snprintf(url,sizeof url,"https://%s.ai",mname);
    char title[80]; snprintf(title,sizeof title,"AI UNKNOWN  %s.ai",mname);
    launch_panel(title,"Domain-guessed URL",url);
    open_url(url);
}

static void cmd_ailist(void){
    /* track categories printed */
    char lastcat[32]="";
    col(T.accent);
    printf("\n");

    for(int m=0;g_ai[m].aliases;m++){
        /* section header per category */
        if(strcmp(g_ai[m].cat,lastcat)!=0){
            strncpy(lastcat,g_ai[m].cat,31);
            col(T.hi);
            printf("  \xe2\x96\x93\xe2\x96\x93\xe2\x96\x93  %-8s  \xe2\x96\x93\xe2\x96\x93\xe2\x96\x93\n",lastcat);
            col(T.accent);
            printf("  %-18s  %-14s  %-32s  %s\n","COMMAND","MAKER","DESCRIPTION","QUERY?");
            printf("  ");for(int i=0;i<72;i++)printf("-");printf("\n");
            rst();
        }
        char aliases[128]; strncpy(aliases,g_ai[m].aliases,127);
        char*first=strtok(aliases,",");while(first&&*first==' ')first++;
        col(m%2==0?T.text:T.dim);
        printf("  ai %-15s  %-14s  %-32s  %s\n",
               first?first:"?",
               g_ai[m].maker,
               g_ai[m].desc,
               g_ai[m].query_url?"YES":"--");
        rst();
    }
    col(T.dim);
    printf("\n  ai <model>             - open homepage\n");
    printf("  ai <model> <question>  - query (YES models open with question pre-filled)\n\n");
    rst();
}

/* ═══════════════════════════════════════════════════════════════════
   FILESYSTEM
   ═══════════════════════════════════════════════════════════════════ */
static void cmd_ls(const char*path){
    char pattern[MAX_PATH];
    if(!path||!*path){char cwd[MAX_PATH];_getcwd(cwd,sizeof cwd);snprintf(pattern,sizeof pattern,"%s\\*",cwd);}
    else snprintf(pattern,sizeof pattern,"%s\\*",path);
    WIN32_FIND_DATAA fd;
    HANDLE h=FindFirstFileA(pattern,&fd);
    if(h==INVALID_HANDLE_VALUE){col(T.err);printf("  [!] Path not found: %s\n",pattern);rst();return;}
    col(T.accent);
    printf("  \xe2\x95\x94\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x97\n");
    rst();
    int count=0,dirs=0;
    do{
        if(strcmp(fd.cFileName,".")==0||strcmp(fd.cFileName,"..")==0)continue;
        int isdir=(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)!=0;
        if(isdir){col(T.hi);printf("  \xe2\x95\x91  \xf0\x9f\x93\x81 %-52s\xe2\x95\x91\n",fd.cFileName);dirs++;}
        else{
            ULONGLONG sz=((ULONGLONG)fd.nFileSizeHigh<<32)|fd.nFileSizeLow;
            char szbuf[24];
            if(sz>=1073741824)snprintf(szbuf,sizeof szbuf,"%.1f GB",sz/1073741824.0);
            else if(sz>=1048576)snprintf(szbuf,sizeof szbuf,"%.1f MB",sz/1048576.0);
            else if(sz>=1024)snprintf(szbuf,sizeof szbuf,"%.1f KB",sz/1024.0);
            else snprintf(szbuf,sizeof szbuf,"%llu B",sz);
            col(T.text);
            char line[80];snprintf(line,sizeof line,"%-42s %12s",fd.cFileName,szbuf);
            printf("  \xe2\x95\x91  \xf0\x9f\x93\x84 %-52s\xe2\x95\x91\n",line);
        }
        rst();count++;
    }while(FindNextFileA(h,&fd));
    FindClose(h);
    col(T.accent);
    printf("  \xe2\x95\x9a\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x9d\n");
    col(T.dim);printf("  %d items  (%d dirs, %d files)\n",count,dirs,count-dirs);rst();
}

static void cmd_cd(const char*p){if(!p||!*p){col(T.err);printf("  [!] cd requires a path\n");rst();return;}if(_chdir(p)!=0){col(T.err);printf("  [!] No such dir: %s\n",p);rst();}else{col(T.ok);printf("  [+] %s\n",p);rst();}}
static void cmd_pwd(void){char cwd[MAX_PATH];_getcwd(cwd,sizeof cwd);col(T.text);printf("  %s\n",cwd);rst();}
static void cmd_mkdir(const char*n){if(!n||!*n){col(T.err);printf("  [!] name?\n");rst();return;}if(_mkdir(n)==0){col(T.ok);printf("  [+] %s\n",n);rst();}else{col(T.err);printf("  [!] %s\n",n);rst();}}
static void cmd_rm(const char*n){if(!n||!*n){col(T.err);printf("  [!] rm <file>\n");rst();return;}if(DeleteFileA(n)){col(T.ok);printf("  [-] %s\n",n);rst();}else{col(T.err);printf("  [!] %s\n",n);rst();}}
static void cmd_rmdir2(const char*n){if(!n||!*n){col(T.err);printf("  [!] rmdir <dir>\n");rst();return;}if(RemoveDirectoryA(n)){col(T.ok);printf("  [-] %s\n",n);rst();}else{col(T.err);printf("  [!] %s (empty?)\n",n);rst();}}
static void cmd_cat(const char*n){if(!n||!*n){col(T.err);printf("  [!] cat <file>\n");rst();return;}FILE*f=fopen(n,"r");if(!f){col(T.err);printf("  [!] %s\n",n);rst();return;}col(T.accent);printf("  ── %s ──\n",n);rst();col(T.text);char buf[512];while(fgets(buf,sizeof buf,f))printf("  %s",buf);fclose(f);rst();printf("\n");}
static void cmd_cp(const char*s,const char*d){if(!s||!*s||!d||!*d){col(T.err);printf("  [!] cp <src> <dst>\n");rst();return;}if(CopyFileA(s,d,FALSE)){col(T.ok);printf("  [+] %s -> %s\n",s,d);rst();}else{col(T.err);printf("  [!] failed\n");rst();}}
static void cmd_mv(const char*s,const char*d){if(!s||!*s||!d||!*d){col(T.err);printf("  [!] mv <src> <dst>\n");rst();return;}if(MoveFileA(s,d)){col(T.ok);printf("  [~] %s -> %s\n",s,d);rst();}else{col(T.err);printf("  [!] failed\n");rst();}}

/* ═══════════════════════════════════════════════════════════════════
   PROCESSES
   ═══════════════════════════════════════════════════════════════════ */
static void cmd_open(const char*app){
    if(!app||!*app){col(T.err);printf("  [!] open <app>\n");rst();return;}
    col(T.accent);printf("  [~] Launching %s",app);
    for(int i=0;i<6;i++){Sleep(130);printf(".");fflush(stdout);}printf("\n");rst();
    HINSTANCE r=ShellExecuteA(NULL,"open",app,NULL,NULL,SW_SHOWNORMAL);
    if((INT_PTR)r>32){col(T.ok);printf("  [+] Launched\n");rst();}
    else{char cmd[512];snprintf(cmd,sizeof cmd,"start \"\" %s",app);
        if(system(cmd)==0){col(T.ok);printf("  [+] Launched via shell\n");rst();}
        else{col(T.err);printf("  [!] Failed: %s\n",app);rst();}}
}

static void cmd_kill(const char*name){
    if(!name||!*name){col(T.err);printf("  [!] kill <name>\n");rst();return;}
    char target[256];strncpy(target,name,251);
    if(!strstr(target,".exe"))strcat(target,".exe");
    HANDLE snap=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    if(snap==INVALID_HANDLE_VALUE){col(T.err);printf("  [!] snapshot fail\n");rst();return;}
    PROCESSENTRY32 pe;pe.dwSize=sizeof pe;int killed=0;
    if(Process32First(snap,&pe))do{
        if(_stricmp(pe.szExeFile,target)==0){
            HANDLE ph=OpenProcess(PROCESS_TERMINATE,FALSE,pe.th32ProcessID);
            if(ph){TerminateProcess(ph,0);CloseHandle(ph);
                col(T.ok);printf("  [-] %s (pid %lu)\n",target,(unsigned long)pe.th32ProcessID);rst();killed++;}
        }
    }while(Process32Next(snap,&pe));
    CloseHandle(snap);
    if(!killed){col(T.err);printf("  [!] Not found: %s\n",target);rst();}
}

static void cmd_ps(void){
    HANDLE snap=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    if(snap==INVALID_HANDLE_VALUE){col(T.err);printf("  [!] snapshot fail\n");rst();return;}
    PROCESSENTRY32 pe;pe.dwSize=sizeof pe;
    col(T.accent);
    printf("  \xe2\x95\x94\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x97\n");
    printf("  \xe2\x95\x91  %-8s  %-40s  %6s  \xe2\x95\x91\n","PID","NAME","THRDS");
    printf("  \xe2\x95\xa0\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\xa3\n");
    rst();
    int count=0;
    if(Process32First(snap,&pe))do{
        col(count%2==0?T.text:T.dim);
        printf("  \xe2\x95\x91  %-8lu  %-40s  %6lu  \xe2\x95\x91\n",
            (unsigned long)pe.th32ProcessID,pe.szExeFile,(unsigned long)pe.cntThreads);
        rst();count++;
    }while(Process32Next(snap,&pe));
    CloseHandle(snap);
    col(T.accent);
    printf("  \xe2\x95\x9a\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x9d\n");
    col(T.dim);printf("  %d processes\n",count);rst();
}

/* ═══════════════════════════════════════════════════════════════════
   SYSINFO
   ═══════════════════════════════════════════════════════════════════ */
static void cmd_sysinfo(void){
    MEMORYSTATUSEX ms;ms.dwLength=sizeof ms;GlobalMemoryStatusEx(&ms);
    ULONGLONG totMB=ms.ullTotalPhys/1048576,freeMB=ms.ullAvailPhys/1048576;
    SYSTEM_INFO si;GetSystemInfo(&si);
    OSVERSIONINFOEXA ov;ZeroMemory(&ov,sizeof ov);ov.dwOSVersionInfoSize=sizeof ov;
    GetVersionExA((LPOSVERSIONINFOA)&ov);
    char host[256]={0};DWORD hs=sizeof host;GetComputerNameA(host,&hs);
    char user[256]={0};DWORD us=sizeof user;GetUserNameA(user,&us);
    unsigned int cpui[4];char brand[49]={0};
    __get_cpuid(0x80000002,&cpui[0],&cpui[1],&cpui[2],&cpui[3]);memcpy(brand,cpui,16);
    __get_cpuid(0x80000003,&cpui[0],&cpui[1],&cpui[2],&cpui[3]);memcpy(brand+16,cpui,16);
    __get_cpuid(0x80000004,&cpui[0],&cpui[1],&cpui[2],&cpui[3]);memcpy(brand+32,cpui,16);
    col(T.accent);
    printf("  \xe2\x95\x94\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90  SYSTEM INFO  \xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x97\n");
    col(T.text);
    printf("  \xe2\x95\x91  Host       : %-38s\xe2\x95\x91\n",host);
    printf("  \xe2\x95\x91  User       : %-38s\xe2\x95\x91\n",user);
    printf("  \xe2\x95\x91  OS         : Windows %lu.%lu  Build %-24lu\xe2\x95\x91\n",
        (unsigned long)ov.dwMajorVersion,(unsigned long)ov.dwMinorVersion,(unsigned long)ov.dwBuildNumber);
    printf("  \xe2\x95\x91  CPU        : %-38s\xe2\x95\x91\n",brand);
    printf("  \xe2\x95\x91  Cores      : %-38lu\xe2\x95\x91\n",(unsigned long)si.dwNumberOfProcessors);
    printf("  \xe2\x95\x91  RAM total  : %llu MB%-32s\xe2\x95\x91\n",totMB,"");
    printf("  \xe2\x95\x91  RAM free   : %llu MB%-32s\xe2\x95\x91\n",freeMB,"");
    col(T.accent);
    printf("  \xe2\x95\x9a\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x9d\n");
    rst();
}

/* ═══════════════════════════════════════════════════════════════════
   SETTINGS
   ═══════════════════════════════════════════════════════════════════ */
static void show_settings(void){
    clr();col(T.accent);
    printf("\n  \xe2\x95\x94\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90  SETTINGS  \xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x97\n");
    printf("  \xe2\x95\x91  Active theme : %-38s\xe2\x95\x91\n",T.name);
    printf("  \xe2\x95\x9a\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x90\xe2\x95\x9d\n\n");
    rst();
    printf("  Themes:\n");
    for(int i=0;i<NUM_THEMES;i++)
        printf("    %s%d) %-10s\033[0m\n",themes[i].accent,i+1,themes[i].name);
    printf("\n  Commands: theme 1-%d | back\n\n",NUM_THEMES);
}

static void handle_setting(char*line){
    char cmd[32]="",arg[128]="";
    sscanf(line,"%31s %127[^\n]",cmd,arg);
    for(char*p=cmd;*p;p++)*p=tolower(*p);
    if(strcmp(cmd,"theme")==0){
        int n=atoi(arg);
        if(n>=1&&n<=NUM_THEMES){g_theme=n-1;col(T.ok);printf("  [+] Theme -> %s\n",T.name);rst();}
        else{col(T.err);printf("  [!] Pick 1-%d\n",NUM_THEMES);rst();}
    }else{col(T.err);printf("  [?] theme 1-%d | back\n",NUM_THEMES);rst();}
}

/* ═══════════════════════════════════════════════════════════════════
   HELP
   ═══════════════════════════════════════════════════════════════════ */
static void cmd_help(void){
    #define H_SEC(t) col(T.hi);printf("\n  \xe2\x96\x88\xe2\x96\x88 " t "\n");rst();
    #define H_ROW(c,d) col(T.text);printf("  %-28s",c);col(T.dim);printf("%s\n",d);rst();

    col(T.accent);
    printf("\n  \xe2\x95\x94");for(int i=0;i<72;i++)printf("\xe2\x95\x90");printf("\xe2\x95\x97\n");
    col(T.hi);
    printf("  \xe2\x95\x91          TECHCORE HUB  -  COMPLETE COMMAND REFERENCE              \xe2\x95\x91\n");
    col(T.accent);
    printf("  \xe2\x95\x9a");for(int i=0;i<72;i++)printf("\xe2\x95\x90");printf("\xe2\x95\x9d\n");
    rst();

    H_SEC("WEB SEARCH")
    H_ROW("search <query>",                "Google search in browser")
    H_ROW("search @<engine> <query>",      "search on specific engine")
    H_ROW("search <domain.com> <query>",   "search WITHIN that domain (site:)")
    H_ROW("search <domain.com>",           "visit domain directly")
    H_ROW("engines",                       "list all search engine aliases")
    H_ROW("visit <domain>",               "open domain in browser")

    H_SEC("AI MODELS")
    H_ROW("ai <model>",                   "open AI model homepage")
    H_ROW("ai <model> <query>",           "query AI directly (if supported)")
    H_ROW("ai claude",                    "open Claude (Anthropic)")
    H_ROW("ai gpt",                       "open ChatGPT (OpenAI)")
    H_ROW("ai gemini",                    "open Gemini (Google)")
    H_ROW("ai perplexity how to sort",    "search Perplexity with query")
    H_ROW("ai ollama llama3",             "search Ollama for llama3")
    H_ROW("ailist",                       "browse all AI models by category")

    H_SEC("BOOKMARKS")
    H_ROW("bookmark list",                "show saved bookmarks")
    H_ROW("bookmark add <n> <url>",    "save a bookmark")
    H_ROW("bookmark go <name>",           "open bookmark in browser")
    H_ROW("bookmark del <name>",          "delete a bookmark")

    H_SEC("FILESYSTEM")
    H_ROW("ls [path]",                   "list directory")
    H_ROW("cd <path>",                   "change directory")
    H_ROW("pwd",                         "print working directory")
    H_ROW("mkdir / rm / rmdir",          "create/delete files & dirs")
    H_ROW("cat <file>",                  "print file contents")
    H_ROW("cp <src> <dst>",              "copy file")
    H_ROW("mv <src> <dst>",              "move / rename")

    H_SEC("PROCESSES")
    H_ROW("open / launch <app>",         "launch application")
    H_ROW("close / kill <name>",         "kill process by name")
    H_ROW("ps / procs",                  "list running processes")

    H_SEC("DIRECTORY NAVIGATION")
    H_ROW("cd <path>",                   "change dir (cd .., cd C:\\path, cd /d D:\\)")
    H_ROW("cd",                          "print current directory")
    H_ROW("ls / dir [path]",             "list directory (colored, with sizes)")
    H_ROW("tree [path]",                 "recursive directory tree")
    H_ROW("pwd",                         "print working directory")

    H_SEC("FILE OPERATIONS")
    H_ROW("mkdir / md <dir>",            "create directory")
    H_ROW("rm / del <file>",             "delete file(s)")
    H_ROW("rmdir / rd <dir>",            "remove directory")
    H_ROW("cp / copy <src> <dst>",       "copy file(s)")
    H_ROW("mv / move <src> <dst>",       "move / rename")
    H_ROW("ren <old> <new>",             "rename file")
    H_ROW("xcopy <src> <dst> [flags]",   "extended copy")
    H_ROW("robocopy <src> <dst> [flags]","robust copy")
    H_ROW("attrib [+/-][R/H/S] <file>",  "get/set attributes")
    H_ROW("cat / type <file>",           "print file contents")
    H_ROW("more <file>",                 "paginated file view")
    H_ROW("fc <f1> <f2>",               "compare two files")
    H_ROW("find / findstr <str> <file>", "search in files")
    H_ROW("cipher /e /d <path>",         "encrypt/decrypt files (EFS)")
    H_ROW("compact /c /u <path>",        "NTFS compress/uncompress")
    H_ROW("icacls <path>",               "view/edit file permissions")
    H_ROW("takeown /f <path>",           "take ownership of file")

    H_SEC("SYSTEM & PROCESSES")
    H_ROW("sys / sysinfo",               "CPU, RAM, OS info (native)")
    H_ROW("systeminfo",                  "full Windows system report")
    H_ROW("ver",                         "Windows version")
    H_ROW("whoami",                      "current user")
    H_ROW("hostname",                    "machine name")
    H_ROW("date / time",                 "current date and time")
    H_ROW("tasklist [/fi filter]",       "list running processes")
    H_ROW("taskkill /f /im <name.exe>",  "kill process by name")
    H_ROW("taskkill /f /pid <pid>",      "kill process by PID")
    H_ROW("ps / procs",                  "styled process list")
    H_ROW("sc start/stop <service>",     "service control")
    H_ROW("reg query/add/delete <key>",  "registry operations")
    H_ROW("wmic <query>",                "WMI queries")
    H_ROW("sfc /scannow",                "system file checker")
    H_ROW("shutdown /s /t 0",           "shut down  (/r = restart)")
    H_ROW("runas /user:<u> <cmd>",       "run as different user")

    H_SEC("NETWORK")
    H_ROW("ipconfig [/all]",             "network adapters and IPs")
    H_ROW("ping <host>",                 "ICMP ping")
    H_ROW("tracert <host>",              "trace route")
    H_ROW("nslookup <host>",             "DNS lookup")
    H_ROW("netstat [-ano]",              "active connections")
    H_ROW("arp -a",                      "ARP table")
    H_ROW("netsh <...>",                 "network shell (full passthrough)")

    H_SEC("ENVIRONMENT & MISC")
    H_ROW("set",                         "list all environment variables")
    H_ROW("set <VAR>",                   "get one variable")
    H_ROW("set <VAR>=<value>",           "set a variable")
    H_ROW("set <VAR>=",                  "delete a variable")
    H_ROW("where <command>",             "find command on PATH")
    H_ROW("echo <text>",                 "print text")
    H_ROW("sort",                        "sort input")
    H_ROW("clip",                        "copy to clipboard")
    H_ROW("<any command>",               "UNKNOWN cmds run via cmd.exe automatically")

    H_SEC("TERMINAL")
    H_ROW("history",                     "show command history")
    H_ROW("settings",                    "change color theme (7 themes)")
    H_ROW("clear",                       "wipe screen")
    H_ROW("exit / quit",                 "close terminal")

    printf("\n");
    #undef H_SEC
    #undef H_ROW
}


/* ═══════════════════════════════════════════════════════════════════
   CMD PASSTHROUGH  –  runs any command through cmd.exe /c
   Preserves the current working directory via SetCurrentDirectoryA
   ═══════════════════════════════════════════════════════════════════ */

/* Execute a command via cmd.exe and stream output live.
   After execution, synchronise our cwd in case the command changed it
   (we use a wrapper that echoes the cwd afterwards). */
static void cmd_passthrough(const char *full_line) {
    if (!full_line || !*full_line) return;

    /* Build: cmd.exe /c "<command> & echo __CWD__=%CD%" */
    /* We capture the cwd echo at the end to stay in sync. */
    char wrapped[2048];
    snprintf(wrapped, sizeof wrapped,
             "cmd.exe /c \"%s & echo __CWD__=%%CD%%\"", full_line);

    col(T.dim);
    printf("\n");
    rst();
    fflush(stdout);

    FILE *pipe = _popen(wrapped, "r");
    if (!pipe) {
        col(T.err); printf("  [!] Failed to execute: %s\n", full_line); rst();
        return;
    }

    char buf[1024];
    char new_cwd[MAX_PATH] = "";
    while (fgets(buf, sizeof buf, pipe)) {
        /* intercept the cwd sync line */
        if (strncmp(buf, "__CWD__=", 8) == 0) {
            strncpy(new_cwd, buf + 8, sizeof new_cwd - 1);
            /* strip trailing newline */
            new_cwd[strcspn(new_cwd, "\r\n")] = '\0';
        } else {
            col(T.text);
            printf("  %s", buf);
            rst();
        }
    }
    _pclose(pipe);

    /* sync directory */
    if (*new_cwd) SetCurrentDirectoryA(new_cwd);

    printf("\n");
}

/* ── Enhanced cd: handles drive switching, cd.., cd\, /d flag ─── */
static void cmd_cd_ex(const char *arg) {
    if (!arg || !*arg) {
        /* cd with no args prints cwd (bash style) */
        char cwd[MAX_PATH]; _getcwd(cwd, sizeof cwd);
        col(T.text); printf("  %s\n", cwd); rst();
        return;
    }

    /* strip optional /d flag */
    const char *path = arg;
    if (_strnicmp(path, "/d", 2) == 0) {
        path += 2;
        while (*path == ' ') path++;
    }

    /* handle bare drive switch: "D:" */
    if (strlen(path) == 2 && isalpha((unsigned char)path[0]) && path[1] == ':') {
        /* switch drive without changing dir on that drive */
        char drv[4] = { path[0], ':', '\\', '\0' };
        if (!SetCurrentDirectoryA(path)) {
            /* drive may not have a saved dir; just go to root */
            SetCurrentDirectoryA(drv);
        }
        char cwd[MAX_PATH]; _getcwd(cwd, sizeof cwd);
        col(T.ok); printf("  [+] %s\n", cwd); rst();
        return;
    }

    if (_chdir(path) != 0) {
        col(T.err); printf("  [!] Cannot navigate to: %s\n", path); rst();
    } else {
        char cwd[MAX_PATH]; _getcwd(cwd, sizeof cwd);
        col(T.ok); printf("  [+] %s\n", cwd); rst();
    }
}

/* ── tree: recursive directory listing ───────────────────── */
static void tree_recurse(const char *dir, const char *prefix, int depth) {
    if (depth > 8) return;   /* safety cap */
    char pattern[MAX_PATH];
    snprintf(pattern, sizeof pattern, "%s\\*", dir);

    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) return;

    /* collect entries */
    char names[512][MAX_PATH];
    int isdir_flags[512];
    int n = 0;
    do {
        if (strcmp(fd.cFileName,".") == 0 || strcmp(fd.cFileName,"..") == 0) continue;
        if (n >= 512) break;
        strncpy(names[n], fd.cFileName, MAX_PATH-1);
        isdir_flags[n] = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        n++;
    } while (FindNextFileA(h, &fd));
    FindClose(h);

    for (int i = 0; i < n; i++) {
        int last = (i == n - 1);
        const char *branch = last ? "\xe2\x94\x94\xe2\x94\x80\xe2\x94\x80 " : "\xe2\x94\x9c\xe2\x94\x80\xe2\x94\x80 ";
        const char *sub_prefix_ext = last ? "    " : "\xe2\x94\x82   ";
        char sub_prefix[256];
        snprintf(sub_prefix, sizeof sub_prefix, "%s%s", prefix, sub_prefix_ext);

        if (isdir_flags[i]) {
            col(T.hi);
            printf("  %s%s%s\\\n", prefix, branch, names[i]);
        } else {
            col(T.text);
            printf("  %s%s%s\n", prefix, branch, names[i]);
        }
        rst();

        if (isdir_flags[i]) {
            char sub_dir[MAX_PATH];
            snprintf(sub_dir, sizeof sub_dir, "%s\\%s", dir, names[i]);
            tree_recurse(sub_dir, sub_prefix, depth + 1);
        }
    }
}

static void cmd_tree(const char *path) {
    char root[MAX_PATH];
    if (!path || !*path) _getcwd(root, sizeof root);
    else strncpy(root, path, sizeof root - 1);

    col(T.accent);
    printf("\n  %s\\\n", root);
    rst();
    tree_recurse(root, "", 0);
    printf("\n");
}

/* ── echo ─────────────────────────────────────────────────── */
static void cmd_echo(const char *arg) {
    if (!arg || !*arg) { printf("\n"); return; }
    /* echo ON/OFF just toggles silently */
    if (_stricmp(arg,"on")==0 || _stricmp(arg,"off")==0) return;
    col(T.text); printf("  %s\n", arg); rst();
}

/* ── set: list / get / set / delete env vars ──────────────── */
static void cmd_set_ex(const char *arg) {
    if (!arg || !*arg) {
        /* list all */
        col(T.accent); printf("\n  Environment Variables:\n\n"); rst();
        /* use cmd passthrough for full list */
        cmd_passthrough("set");
        return;
    }
    /* check for = sign */
    const char *eq = strchr(arg, '=');
    if (eq) {
        /* set VAR=VALUE */
        char var[256]="", val[1024]="";
        int vlen = (int)(eq - arg);
        strncpy(var, arg, vlen < 255 ? vlen : 255);
        strncpy(val, eq+1, 1023);
        if (*val) {
            SetEnvironmentVariableA(var, val);
            col(T.ok); printf("  [+] %s = %s\n", var, val); rst();
        } else {
            /* delete */
            SetEnvironmentVariableA(var, NULL);
            col(T.ok); printf("  [-] %s (deleted)\n", var); rst();
        }
    } else {
        /* get single var */
        char val[2048]="";
        if (GetEnvironmentVariableA(arg, val, sizeof val)) {
            col(T.hi);   printf("  %s", arg);
            col(T.dim);  printf(" = ");
            col(T.text); printf("%s\n", val); rst();
        } else {
            col(T.err); printf("  [!] Not set: %s\n", arg); rst();
        }
    }
}

/* ── type (same as cat but uses CMD for binary-safe output) ── */
static void cmd_type(const char *name) {
    if (!name||!*name){col(T.err);printf("  [!] type <file>\n");rst();return;}
    col(T.accent); printf("  -- %s --\n", name); rst();
    FILE *f = fopen(name, "r");
    if (!f) { col(T.err); printf("  [!] Cannot open: %s\n", name); rst(); return; }
    col(T.text);
    char buf[512];
    while (fgets(buf, sizeof buf, f)) printf("  %s", buf);
    fclose(f); rst(); printf("\n");
}

/* ── ver: Windows version string ─────────────────────────── */
static void cmd_ver(void) {
    OSVERSIONINFOEXA ov; ZeroMemory(&ov,sizeof ov); ov.dwOSVersionInfoSize=sizeof ov;
    GetVersionExA((LPOSVERSIONINFOA)&ov);
    col(T.accent);
    printf("\n  Microsoft Windows [Version %lu.%lu.%lu]\n\n",
           (unsigned long)ov.dwMajorVersion,
           (unsigned long)ov.dwMinorVersion,
           (unsigned long)ov.dwBuildNumber);
    rst();
}

/* ── whoami / hostname ────────────────────────────────────── */
static void cmd_whoami(void) {
    char user[256]={0}; DWORD us=sizeof user; GetUserNameA(user,&us);
    char host[256]={0}; DWORD hs=sizeof host; GetComputerNameA(host,&hs);
    col(T.text); printf("  %s\\%s\n", host, user); rst();
}
static void cmd_hostname(void) {
    char host[256]={0}; DWORD hs=sizeof host; GetComputerNameA(host,&hs);
    col(T.text); printf("  %s\n", host); rst();
}

/* ── date/time ────────────────────────────────────────────── */
static void cmd_datetime(void) {
    SYSTEMTIME st; GetLocalTime(&st);
    col(T.text);
    printf("  Date: %04d-%02d-%02d  (%s)\n",
           st.wYear, st.wMonth, st.wDay,
           (const char*[]){"Sun","Mon","Tue","Wed","Thu","Fri","Sat"}[st.wDayOfWeek]);
    printf("  Time: %02d:%02d:%02d.%03d\n",
           st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    rst();
}

/* ── tasklist: styled (calls cmd passthrough internally) ─── */
static void cmd_tasklist(const char *arg) {
    char cmd2[512];
    if (arg && *arg)
        snprintf(cmd2, sizeof cmd2, "tasklist %s", arg);
    else
        strcpy(cmd2, "tasklist");
    cmd_passthrough(cmd2);
}

/* ── taskkill ─────────────────────────────────────────────── */
static void cmd_taskkill(const char *arg) {
    if (!arg||!*arg){col(T.err);printf("  [!] taskkill /f /im <name.exe>  or  taskkill /f /pid <pid>\n");rst();return;}
    char cmd2[512]; snprintf(cmd2,sizeof cmd2,"taskkill %s",arg);
    cmd_passthrough(cmd2);
}

/* ── Generic network / system commands (styled passthrough) ─ */
static void cmd_net_pass(const char *cmd_name, const char *arg) {
    char cmd2[1024];
    if (arg && *arg)
        snprintf(cmd2, sizeof cmd2, "%s %s", cmd_name, arg);
    else
        strncpy(cmd2, cmd_name, sizeof cmd2 - 1);
    col(T.dim); printf("  [net] %s\n\n", cmd2); rst();
    cmd_passthrough(cmd2);
}

/* ── shutdown ─────────────────────────────────────────────── */
static void cmd_shutdown_ex(const char *arg) {
    if (!arg||!*arg) {
        col(T.dim);
        printf("  Usage:\n");
        printf("    shutdown /s /t 0       shut down now\n");
        printf("    shutdown /r /t 0       restart now\n");
        printf("    shutdown /l            log off\n");
        printf("    shutdown /a            abort scheduled shutdown\n\n");
        rst(); return;
    }
    char cmd2[512]; snprintf(cmd2,sizeof cmd2,"shutdown %s",arg);
    col(T.err); printf("  [!] Executing: %s\n", cmd2); rst();
    cmd_passthrough(cmd2);
}

/* ── clip: copy stdin/arg to clipboard ───────────────────── */
static void cmd_clip(const char *arg) {
    char cmd2[1024];
    if (arg && *arg)
        snprintf(cmd2, sizeof cmd2, "echo %s | clip", arg);
    else
        strcpy(cmd2, "clip");
    cmd_passthrough(cmd2);
    col(T.ok); printf("  [+] Copied to clipboard\n"); rst();
}

/* ═══════════════════════════════════════════════════════════════════
   MAIN
   ═══════════════════════════════════════════════════════════════════ */
static char*ltrim(char*s){while(isspace((unsigned char)*s))s++;return s;}
static char*rest_of(char*s){while(*s&&!isspace((unsigned char)*s))s++;while(*s&&isspace((unsigned char)*s))s++;return s;}

int main(void){
    enable_vt();
    srand((unsigned)time(NULL));
    SetConsoleTitleA("TECHCORE HUB  |  SHADOW TERMINAL");

    /* set console size */
    HANDLE con=GetStdHandle(STD_OUTPUT_HANDLE);
    SMALL_RECT wr={0,0,149,44};SetConsoleWindowInfo(con,TRUE,&wr);
    COORD bs={150,5000};SetConsoleScreenBufferSize(con,bs);

    bm_load();

    char input[1024];

    /* ── BOOT SEQUENCE ── */
    clr();
    col(T.rain);for(int i=0;i<5;i++){print_rain();Sleep(40);}rst();
    draw_logo();
    col(T.rain);for(int i=0;i<4;i++){print_rain();Sleep(40);}rst();
    col(T.ok);
    printf("\n  [+] Boot complete.  Web + AI + FS + CMD + Process core online.\n");
    col(T.dim);
    printf("  [*] 'help' = all commands  |  ANY cmd.exe command works natively\n\n");
    rst();
    Sleep(800);

    /* ── MAIN LOOP ── */
    while(1){
        clr();
        draw_logo();
        draw_header();
        col(T.rain);for(int i=0;i<2;i++){print_rain();Sleep(30);}rst();
        printf("\n");

        /* prompt */
        char cwd[MAX_PATH];_getcwd(cwd,sizeof cwd);
        col(T.accent);printf("  \xe2\x94\x8c\xe2\x94\x80[");
        col(T.hi);    printf("root@TECHCOREHUB");
        col(T.dim);   printf(":%s",cwd);
        col(T.accent);printf("]\n  \xe2\x94\x94\xe2\x94\x80\xe2\x94\x80> ");
        rst();fflush(stdout);

        if(!fgets(input,sizeof input,stdin))break;
        input[strcspn(input,"\n")]='\0';
        char*line=ltrim(input);
        if(!*line)continue;

        hist_push(line);

        char verb[64]="";
        sscanf(line,"%63s",verb);
        for(char*p=verb;*p;p++)*p=tolower(*p);
        char*arg=ltrim(rest_of(line));

        /* ── DISPATCH ── */
        if(!strcmp(verb,"exit")||!strcmp(verb,"quit")){
            do_exit:
            clr();col(T.accent);
            printf("\n  [*] Terminating shadow session");
            for(int i=0;i<6;i++){Sleep(170);printf(".");fflush(stdout);}
            printf("\n");col(T.dim);printf("  Logs erased. Stay in the shadows.\n\n");rst();
            Sleep(900);break;
        }
        else if(!strcmp(verb,"clear")){
            system("cls");
            /* sit at a plain prompt after clearing — no logo redraw */
            while(1){
                char cwd2[MAX_PATH];_getcwd(cwd2,sizeof cwd2);
                col(T.accent);printf("  ┌─[");
                col(T.hi);printf("root@TECHCOREHUB");
                col(T.dim);printf(":%s",cwd2);
                col(T.accent);printf("]\n  └──> ");
                rst();fflush(stdout);
                if(!fgets(input,sizeof input,stdin))goto end;
                input[strcspn(input,"\n")]='\0';
                char*l2=ltrim(input);
                if(!*l2)continue;
                /* break back to main loop for any real command */
                /* push to history and re-feed through dispatch by breaking */
                hist_push(l2);
                /* if they type clear again, clear again */
                if(!strcmp(l2,"clear")){system("cls");continue;}
                /* otherwise copy back into input and break to redispatch */
                strncpy(input,l2,sizeof input-1);
                break;
            }
            /* re-parse and dispatch the command typed after clear */
            char*line2=ltrim(input);
            if(!*line2)continue;
            char verb2[64]="";
            sscanf(line2,"%63s",verb2);
            for(char*p=verb2;*p;p++)*p=tolower(*p);
            char*arg2=ltrim(rest_of(line2));
            if(!strcmp(verb2,"exit")||!strcmp(verb2,"quit"))goto do_exit;
            else if(!strcmp(verb2,"help"))         {cmd_help();system("pause>nul");}
            else if(!strcmp(verb2,"search"))       {cmd_search(arg2);Sleep(300);system("pause>nul");}
            else if(!strcmp(verb2,"engines"))      {cmd_engines();system("pause>nul");}
            else if(!strcmp(verb2,"visit")||!strcmp(verb2,"goto")){cmd_visit(arg2);Sleep(300);system("pause>nul");}
            else if(!strcmp(verb2,"ai"))           {cmd_ai(arg2);Sleep(300);system("pause>nul");}
            else if(!strcmp(verb2,"ailist"))       {cmd_ailist();system("pause>nul");}
            else if(!strcmp(verb2,"bookmark")||!strcmp(verb2,"bm")){cmd_bookmark(arg2);Sleep(200);}
            else if(!strcmp(verb2,"ls")||!strcmp(verb2,"dir")){cmd_ls(*arg2?arg2:NULL);}
            else if(!strcmp(verb2,"cd")||!strcmp(verb2,"chdir")) {cmd_cd_ex(arg2);}
            else if(!strcmp(verb2,"pwd"))          {cmd_pwd();}
            else if(!strcmp(verb2,"mkdir")||!strcmp(verb2,"md")) {cmd_mkdir(arg2);}
            else if(!strcmp(verb2,"rm"))           {cmd_rm(arg2);}
            else if(!strcmp(verb2,"rmdir")||!strcmp(verb2,"rd")) {cmd_rmdir2(arg2);}
            else if(!strcmp(verb2,"cat"))          {cmd_cat(arg2);system("pause>nul");}
            else if(!strcmp(verb2,"cp")){char s[512]="",d[512]="";sscanf(arg2,"%511s %511s",s,d);cmd_cp(s,d);}
            else if(!strcmp(verb2,"mv")){char s[512]="",d[512]="";sscanf(arg2,"%511s %511s",s,d);cmd_mv(s,d);}
            else if(!strcmp(verb2,"open")||!strcmp(verb2,"launch")){cmd_open(arg2);Sleep(400);}
            else if(!strcmp(verb2,"close")||!strcmp(verb2,"kill")){cmd_kill(arg2);Sleep(400);}
            else if(!strcmp(verb2,"ps")||!strcmp(verb2,"procs")){cmd_ps();system("pause>nul");}
            else if(!strcmp(verb2,"sys")||!strcmp(verb2,"sysinfo")){cmd_sysinfo();system("pause>nul");}
            else if(!strcmp(verb2,"tree"))      {cmd_tree(arg2);}
            else if(!strcmp(verb2,"echo"))      {cmd_echo(arg2);}
            else if(!strcmp(verb2,"set"))       {cmd_set_ex(arg2);}
            else if(!strcmp(verb2,"type"))      {cmd_type(arg2);}
            else if(!strcmp(verb2,"ver"))       {cmd_ver();}
            else if(!strcmp(verb2,"whoami"))    {cmd_whoami();}
            else if(!strcmp(verb2,"hostname"))  {cmd_hostname();}
            else if(!strcmp(verb2,"date")||!strcmp(verb2,"time")){cmd_datetime();}
            else if(!strcmp(verb2,"tasklist"))  {cmd_tasklist(arg2);}
            else if(!strcmp(verb2,"taskkill"))  {cmd_taskkill(arg2);}
            else if(!strcmp(verb2,"shutdown"))  {cmd_shutdown_ex(arg2);}
            else if(!strcmp(verb2,"clip"))      {cmd_clip(arg2);}
            else if(!strcmp(verb2,"ping")||!strcmp(verb2,"tracert")||
                    !strcmp(verb2,"nslookup")||!strcmp(verb2,"netstat")||
                    !strcmp(verb2,"ipconfig")||!strcmp(verb2,"arp")||
                    !strcmp(verb2,"netsh"))     {cmd_net_pass(verb2,arg2);}
            else if(!strcmp(verb2,"del")||!strcmp(verb2,"ren")||
                    !strcmp(verb2,"move")||!strcmp(verb2,"copy")||
                    !strcmp(verb2,"xcopy")||!strcmp(verb2,"robocopy")||
                    !strcmp(verb2,"attrib")||!strcmp(verb2,"fc")||
                    !strcmp(verb2,"find")||!strcmp(verb2,"findstr")||
                    !strcmp(verb2,"more")||!strcmp(verb2,"sort")||
                    !strcmp(verb2,"where")||!strcmp(verb2,"sc")||
                    !strcmp(verb2,"reg")||!strcmp(verb2,"wmic")||
                    !strcmp(verb2,"sfc")||!strcmp(verb2,"systeminfo")) {cmd_passthrough(line2);}
            else if(!strcmp(verb2,"history"))      {cmd_history();Sleep(200);}
            else if(!strcmp(verb2,"settings")||!strcmp(verb2,"config")){
                while(1){show_settings();
                    col(T.prompt);printf("  config> ");rst();fflush(stdout);
                    if(!fgets(input,sizeof input,stdin))goto end;
                    input[strcspn(input,"\n")]='\0';
                    char*lc=ltrim(input);if(!*lc)continue;
                    if(!strcmp(lc,"back")||!strcmp(lc,"exit"))break;
                    handle_setting(lc);Sleep(250);}
            }
            else{ cmd_passthrough(line2); }
            Sleep(300);
            continue;
        }
        else if(!strcmp(verb,"help"))                         {cmd_help();system("pause>nul");}
        /* WEB */
        else if(!strcmp(verb,"search"))                       {cmd_search(arg);Sleep(300);system("pause>nul");}
        else if(!strcmp(verb,"engines"))                      {cmd_engines();system("pause>nul");}
        else if(!strcmp(verb,"visit")||!strcmp(verb,"goto"))  {cmd_visit(arg);Sleep(300);system("pause>nul");}
        /* AI */
        else if(!strcmp(verb,"ai"))                           {cmd_ai(arg);Sleep(300);system("pause>nul");}
        else if(!strcmp(verb,"ailist"))                       {cmd_ailist();system("pause>nul");}
        /* BOOKMARKS */
        else if(!strcmp(verb,"bookmark")||!strcmp(verb,"bm")) {cmd_bookmark(arg);Sleep(200);}
        /* FS */
        else if(!strcmp(verb,"ls")||!strcmp(verb,"dir"))      {cmd_ls(*arg?arg:NULL);}
        else if(!strcmp(verb,"cd")||!strcmp(verb,"chdir"))    {cmd_cd_ex(arg);}
        else if(!strcmp(verb,"pwd"))                          {cmd_pwd();}
        else if(!strcmp(verb,"mkdir")||!strcmp(verb,"md"))    {cmd_mkdir(arg);}
        else if(!strcmp(verb,"rm"))                           {cmd_rm(arg);}
        else if(!strcmp(verb,"rmdir")||!strcmp(verb,"rd"))    {cmd_rmdir2(arg);}
        else if(!strcmp(verb,"cat"))                          {cmd_cat(arg);system("pause>nul");}
        else if(!strcmp(verb,"cp")){char s[512]="",d[512]="";sscanf(arg,"%511s %511s",s,d);cmd_cp(s,d);}
        else if(!strcmp(verb,"mv")){char s[512]="",d[512]="";sscanf(arg,"%511s %511s",s,d);cmd_mv(s,d);}
        /* PROCS */
        else if(!strcmp(verb,"open")||!strcmp(verb,"launch")) {cmd_open(arg);Sleep(400);}
        else if(!strcmp(verb,"close")||!strcmp(verb,"kill"))  {cmd_kill(arg);Sleep(400);}
        else if(!strcmp(verb,"ps")||!strcmp(verb,"procs"))    {cmd_ps();system("pause>nul");}
        /* SYS */
        else if(!strcmp(verb,"sys")||!strcmp(verb,"sysinfo")) {cmd_sysinfo();system("pause>nul");}
        /* ── CMD-NATIVE COMMANDS ── */
        else if(!strcmp(verb,"tree"))                         {cmd_tree(arg);}
        else if(!strcmp(verb,"echo"))                         {cmd_echo(arg);}
        else if(!strcmp(verb,"set"))                          {cmd_set_ex(arg);}
        else if(!strcmp(verb,"type"))                         {cmd_type(arg);}
        else if(!strcmp(verb,"ver"))                          {cmd_ver();}
        else if(!strcmp(verb,"whoami"))                       {cmd_whoami();}
        else if(!strcmp(verb,"hostname"))                     {cmd_hostname();}
        else if(!strcmp(verb,"date")||!strcmp(verb,"time"))   {cmd_datetime();}
        else if(!strcmp(verb,"tasklist"))                     {cmd_tasklist(arg);}
        else if(!strcmp(verb,"taskkill"))                     {cmd_taskkill(arg);}
        else if(!strcmp(verb,"shutdown"))                     {cmd_shutdown_ex(arg);}
        else if(!strcmp(verb,"clip"))                         {cmd_clip(arg);}
        /* network / system passthrough with label */
        else if(!strcmp(verb,"ping")||!strcmp(verb,"tracert")||
                !strcmp(verb,"nslookup")||!strcmp(verb,"netstat")||
                !strcmp(verb,"ipconfig")||!strcmp(verb,"arp")||
                !strcmp(verb,"netsh"))                        {cmd_net_pass(verb,arg);}
        /* these pass straight through - del/ren/move/copy/xcopy/robocopy/attrib/fc/find/findstr/more/sort/cipher/compact/icacls/sc/reg/wmic/sfc/chkdsk/systeminfo/runas */
        else if(!strcmp(verb,"del")||!strcmp(verb,"ren")||
                !strcmp(verb,"move")||!strcmp(verb,"copy")||
                !strcmp(verb,"xcopy")||!strcmp(verb,"robocopy")||
                !strcmp(verb,"attrib")||!strcmp(verb,"fc")||
                !strcmp(verb,"find")||!strcmp(verb,"findstr")||
                !strcmp(verb,"more")||!strcmp(verb,"sort")||
                !strcmp(verb,"cipher")||!strcmp(verb,"compact")||
                !strcmp(verb,"icacls")||!strcmp(verb,"cacls")||
                !strcmp(verb,"sc")||!strcmp(verb,"reg")||
                !strcmp(verb,"wmic")||!strcmp(verb,"sfc")||
                !strcmp(verb,"dism")||!strcmp(verb,"chkdsk")||
                !strcmp(verb,"systeminfo")||!strcmp(verb,"runas")||
                !strcmp(verb,"takeown")||!strcmp(verb,"format")||
                !strcmp(verb,"diskpart")||!strcmp(verb,"where"))  {cmd_passthrough(line);}
        else if(!strcmp(verb,"history"))                      {cmd_history();Sleep(200);}
        else if(!strcmp(verb,"settings")||!strcmp(verb,"config")){
            while(1){
                show_settings();
                col(T.prompt);printf("  config> ");rst();fflush(stdout);
                if(!fgets(input,sizeof input,stdin))goto end;
                input[strcspn(input,"\n")]='\0';
                char*l=ltrim(input);if(!*l)continue;
                if(!strcmp(l,"back")||!strcmp(l,"exit"))break;
                handle_setting(l);Sleep(250);
            }
        }
        /* ── CMD PASSTHROUGH: any unrecognised command goes to cmd.exe ─── */
        else{ cmd_passthrough(line); }
        Sleep(280);
    }
end:
    rst();return 0;
}
