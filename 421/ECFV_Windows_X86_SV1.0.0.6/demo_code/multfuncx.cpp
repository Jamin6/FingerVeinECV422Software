#include <stdio.h>
#include <time.h>
#ifdef _WIN32
#include <io.h>
#include <atlbase.h>
#include <direct.h>
#include "shellapi.h"
#pragma comment(lib,"version.lib")
#include <Psapi.h>
#pragma comment(lib, "psapi.lib")
#else
#include <stdarg.h>
#include <unistd.h>
#include <dlfcn.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <dirent.h>
#include <stdlib.h>
#endif //_WIN32

#include <mutex>
#include <iostream>
#include <algorithm>
#include <fstream>
#include "multfuncx.h"

using namespace std;
//mutex g_logmutex;
#define EC_MAX_LOG_SIZE     (20 * 1024 * 1024)

long is_timeout(long &nstim, int timout)
{
    long ctim, utim, rtim;

    ctim = get_millisecond();
    if (nstim == 0) { nstim = ctim; }
    utim = (ctim - nstim)/1000;
    rtim = timout - utim;

    return rtim;
}

// 20221031 chenzy 增加毫秒超时逻辑更精确
long is_timeout_ms(long &nstim, long timout)
{
    long ctim, utim, rtim;

    ctim = get_millisecond();
    if (nstim == 0) { nstim = ctim; }
    utim = (ctim - nstim);
    rtim = timout - utim;

    return rtim;
}

long get_millisecond()
{
    unsigned long nret = 0;
    static unsigned long btime = 0;
    #if defined(_WIN32)         // Windows
        nret = GetTickCount();
    #elif defined(__linux__)    // Linux
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        nret = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    #endif
    if (btime == 0) { btime = nret - (nret % 1000); }
    nret = nret - btime;
    return (long)nret;
}

static void empty_dladdr() {}
string get_module_path(int flag)
{
    string sret = "";

    #ifdef _WIN32
        char chpath[1024] = { 0 };
        HMODULE hMIns = _AtlBaseModule.GetModuleInstance();
        GetModuleFileName(hMIns, (char *)chpath, sizeof(chpath));
        sret = chpath;
    #else
        string wdir;
        Dl_info dl_info;
        dladdr((void*)empty_dladdr, &dl_info);
        string path(dl_info.dli_fname);
        wdir = path;
        if (wdir.substr(0, 1) == ".")
        {
            sret = run_cmd("pwd");
            if (sret[sret.length() - 1] == 10) { sret = sret.substr(0, sret.size() - 1); }
            sret = sret + wdir.substr(1, wdir.length() - 1);
        }
        else
        {
            sret = wdir;
        }
    #endif
    if (flag == 1)
    {
        sret = sret.substr(0, sret.find_last_of(PATH_SEPARATOR) + 1);
    }
    else if (flag == 2)
    {
        sret = sret.substr(sret.find_last_of(PATH_SEPARATOR) + 1);
    }
    return sret;
}

string get_application_path(int flag)
{
    char szpath[260] = { 0 };
    string sret = "";

    #ifdef _WIN32
        long Pid = 0;
        Pid = GetCurrentProcessId();
        HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, Pid);
        GetModuleFileNameEx(hProcess, NULL, szpath, sizeof(szpath));
        CloseHandle(hProcess);
        hProcess = NULL;
        sret = szpath;
    #else
        if (readlink("/proc/self/exe", szpath, 260) > 0)
        {
            sret = szpath;
        }
    #endif
    if (flag == 1)
    {
        sret = sret.substr(0, sret.find_last_of(PATH_SEPARATOR) + 1);
    }
    else if (flag == 2)
    {
        sret = sret.substr(sret.find_last_of(PATH_SEPARATOR) + 1);
    }
    return sret;
}

string get_self_name()
{
    string sret = "";

    sret = get_module_path(2);
    return sret;
}

string str_to_lower(string srcstr)
{
    transform(srcstr.begin(), srcstr.end(), srcstr.begin(), ::tolower);
    return srcstr;
}

string str_to_upper(string srcstr)
{
    transform(srcstr.begin(), srcstr.end(), srcstr.begin(), ::toupper);
    return srcstr;
}

string str_trim(string srcstr)
{
    string sret = srcstr;
    if (sret.empty()) { return sret; }
    sret.erase(0, sret.find_first_not_of(" "));
    sret.erase(sret.find_last_not_of(" ") + 1);

    return sret;
}

int HexStrToByteAry(string sHex, unsigned char * pdstbuf, int * pdstlen, char chsplit)
{
    int i = 0, j = 0, bytelen = 0, nbyte = 0;
    string srcstr, strbyte, strsplit = " ";

    srcstr = str_trim(sHex);
    strsplit[0] = chsplit;
    if (chsplit != 0) { str_replace(srcstr, strsplit, ""); }
    bytelen = ((int)srcstr.size()) / 2;
    *pdstlen = bytelen;

    for (i = 0; i < bytelen; i++)
    {
        strbyte = srcstr.substr(i * 2, 2);
        sscanf(strbyte.data(), "%x", &nbyte);
        pdstbuf[j] = (unsigned char)nbyte; j += 1;
    }
    return bytelen;
}

string BytesToHexStr(unsigned char * psrcbuf, int nsrclen, char chsplit)
{
    if (psrcbuf == NULL || nsrclen == 0) { return ""; }
    int i = 0, j = 0, high = 0, low = 0, nlen = nsrclen * 3;
    char Tbl_ByteTo16Str[16] = { '0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F' };
    unsigned char *pbuf = nullptr;
    string sret = "";

    pbuf = (unsigned char *)malloc(nlen);
    memset(pbuf, 0, nlen);
    if (chsplit == 0)
    {
        for (i = 0; i < nsrclen; i++)
        {
            high = psrcbuf[i] / 16; low = psrcbuf[i] % 16;
            pbuf[j] = Tbl_ByteTo16Str[high]; j += 1;
            pbuf[j] = Tbl_ByteTo16Str[low]; j += 1;
        }
    }
    else
    {
        high = psrcbuf[0] / 16; low = psrcbuf[0] % 16;
        pbuf[j] = Tbl_ByteTo16Str[high]; j += 1;
        pbuf[j] = Tbl_ByteTo16Str[low]; j += 1;
        for (int i = 1; i < nsrclen; i++)
        {
            high = psrcbuf[i] / 16; low = psrcbuf[i] % 16;
            pbuf[j] = chsplit; j += 1;
            pbuf[j] = Tbl_ByteTo16Str[high]; j += 1;
            pbuf[j] = Tbl_ByteTo16Str[low]; j += 1;
        }
    }

    sret = (char *)pbuf;
    free(pbuf); pbuf = nullptr;
    return sret;
}

void free_malloc(char **pbuf)
{
    if (*pbuf)
    {
        free(*pbuf);
    }
    *pbuf = NULL;
}

void ec_sleep(int nms)
{
    #ifdef _WIN32
        Sleep(nms);
    #else
        usleep(nms * 1000);
    #endif // _WIN32
}

void play_sound(string sndfile, int nflag)
{
    string spara;
    #ifdef _WIN32
        #include <mmsystem.h>
        #pragma comment(lib, "winmm.lib")
        if (file_exist(sndfile.data()))
        {
            if (nflag == 1)
            {
                sndPlaySoundA(sndfile.data(), SND_ASYNC);
            }
            else
            {
                sndPlaySoundA(sndfile.data(), SND_SYNC);
            }
        }
    #else
        if (file_exist(sndfile.data()))
        {
            spara = "aplay ";
            spara += sndfile;
            spara += " >/dev/null 2>&1";
            int nret = system(spara.data());
            (void)nret;
        }
    #endif // _WIN32
}

string get_system_time(int nflag)
{
    int nY, nM, nD, nH, nMin, nS, nMS, nW;
    string sret = "";

#ifdef _WIN32
    SYSTEMTIME st;
    GetLocalTime(&st);
    nY = st.wYear; nM = st.wMonth; nD = st.wDay; nW = st.wDayOfWeek;
    nH = st.wHour; nMin = st.wMinute; nS = st.wSecond; nMS = st.wMilliseconds;
#else
    time_t tmpTime;
    struct tm *p_tm;
    struct timeval tv;
    gettimeofday(&tv, NULL);
    tmpTime = time(NULL);
    p_tm = localtime(&tmpTime);

    nY = 1900 + p_tm->tm_year; nM = p_tm->tm_mon + 1; nD = p_tm->tm_mday;
    nH = p_tm->tm_hour; nMin = p_tm->tm_min; nS = p_tm->tm_sec; nMS = (int)(tv.tv_usec / 1000);
    nW = p_tm->tm_wday;
#endif // _WIN32

    if (nflag == 0)       { sret = str_format("%04d-%02d-%02d %02d:%02d:%02d", nY, nM, nD, nH, nMin, nS); }
    else if (nflag == 1)  { sret = str_format("%04d%02d%02d%02d%02d%02d", nY, nM, nD, nH, nMin, nS); }
    else if (nflag == 2)  { sret = str_format("%04d-%02d-%02d", nY, nM, nD); }
    else if (nflag == 3)  { sret = str_format("%02d:%02d:%02d", nH, nMin, nS); }
    else if (nflag == 4)  { sret = str_format("%04d%02d%02d", nY, nM, nD); }
    else if (nflag == 5)  { sret = str_format("%02d%02d%02d", nH, nMin, nS); }
    else if (nflag == 6)  { sret = str_format("%4d", nY); }
    else if (nflag == 7)  { sret = str_format("%4d", nY);   sret = sret.substr(2, 2); }
    else if (nflag == 8)  { sret = str_format("%02d", nM); }
    else if (nflag == 9)  { sret = str_format("%02d", nD); }
    else if (nflag == 10) { sret = str_format("%d", nW); }
    else if (nflag == 11) { sret = str_format("%04d-%02d-%02d %02d:%02d:%02d %03d", nY, nM, nD, nH, nMin, nS, nMS); }
    else if (nflag == 12) { sret = str_format("%02d:%02d:%02d %03d", nH, nMin, nS, nMS); }
    else if (nflag == 13) { sret = str_format("%04d%02d%02d_%02d%02d%02d_%03d", nY, nM, nD, nH, nMin, nS, nMS); }
    return sret;
}

string str_format(const char * _Format, ...)
{
    int nlen = 0;
    char *pbuf = nullptr;
    string sret;
    va_list args;

    va_start(args, _Format);
    nlen = vsnprintf(nullptr, 0, _Format, args);
    va_end(args);
    pbuf = (char *)malloc(nlen + 1);
    memset(pbuf, 0, nlen + 1);

    va_start(args, _Format);
    vsprintf(pbuf, _Format, args);
    va_end(args);

    sret = pbuf;
    free_malloc(&pbuf);
    return sret;
}

int get_file_size(const char * pfile_name)
{
    int nsize = 0;
    FILE *fp = NULL;
    if (!pfile_name || !pfile_name[0]) return (-3);
    fp = fopen(pfile_name, "rb");
    if (!fp) { return -18; }

    fseek(fp, 0, SEEK_END);
    nsize = (int)ftell(fp);
    if (fp) { fclose(fp); fp = NULL; }
    return nsize;
}

int read_file(const char *pfile_name, void * pbuf, int nsize)
{
    FILE *fp = NULL;
    if (!pfile_name || !pfile_name[0]) { return (0); }
    if (!pbuf || nsize <= 0) return (0);
    fp = fopen(pfile_name, "rb");
    if (!fp) { return (0); }

    nsize = (int)fread(pbuf, 1, nsize, fp);
    if (fp) { fclose(fp); fp = NULL; }
    return (nsize);
}

int write_file(const char *pfile_name, void * pbuf, int nsize, int nAdd)
{
    FILE *fp = NULL; int npos = 0;
    bool bexist = false;
    string scmd = "", strpath = "", strfile = "";

    if (!pfile_name || !pfile_name[0]) { return (0); }
    if (!pbuf || nsize <= 0) { return (0); }

    bexist = file_exist(pfile_name);
    scmd = string("chmod 777 ") + (char *)pfile_name;
    // ===== 检查文件对应的路径是否存在，如果不存在，则自动创建 ==================
    strfile = pfile_name;
    npos = (int)strfile.find_last_of('\\');
    if (npos > 0)
    {
        strpath = strfile.substr(0, npos);
        if (!file_exist(strpath.data())) { create_path(strpath.data()); }
    }
    else
    {
        npos = (int)strfile.find_last_of('/');
        if (npos > 0)
        {
            strpath = strfile.substr(0, npos);
            if (!file_exist(strpath.data())) { create_path(strpath.data()); }
        }
    }
    // ========================================================================
    fp = fopen(pfile_name, nAdd ? "ab" : "wb");
    if (!fp) { return (0); }
    nsize = (int)fwrite(pbuf, 1, nsize, fp);
    if (fp) { fclose(fp); fp = NULL; }
    #ifndef _WIN32
        if (!bexist && getuid() == 0) { run_cmd(scmd); }
    #endif
    return nsize;
}

void write_log_file(string strLog)
{
    string slog, spath, sfile, scmd;
    bool bexist = false;
    FILE *fp = NULL;

    slog = get_system_time(0) + " " + strLog + "\n";
    spath = get_application_path(1) + string("runlog") + PATH_SEPARATOR;
    if (!file_exist(spath.data()))
    {
        if (!create_path(spath.data())) { return; }
    }
    sfile = spath + get_system_time(4) + "_logfile.txt";
    bexist = file_exist(sfile.data());
    scmd = "chmod 777 " + sfile;
    //g_logmutex.lock();
    fp = fopen(sfile.data(), "ab");
    if (fp)
    {
        fwrite(slog.data(), 1, slog.size(), fp);
        fclose(fp); fp = NULL;
    }
    //g_logmutex.unlock();

    #ifndef _WIN32
        if (!bexist && getuid() == 0) { run_cmd(scmd); }
    #endif
}

void write_log_fileEx(const char *p_FILE_, int n_LINE_, const char * _Format, ...)
{
    int nlen = 0;
    char *pbuf = nullptr;
    string slog, sfmt, spath, sdate, stime, sfile;
    static string olddate = "20000101", curdate = "";
    FILE *fp = NULL;

    do
    {
        va_list args;

        va_start(args, _Format);
        nlen = vsnprintf(nullptr, 0, _Format, args);
        va_end(args);
        pbuf = (char *)malloc(nlen + 1);
        memset(pbuf, 0, nlen + 1);

        va_start(args, _Format);
        vsprintf(pbuf, _Format, args);
        va_end(args);

        sfmt = pbuf;
        stime = get_system_time(11);
        slog = stime + string(" ") + p_FILE_ + string(" ") + to_string(n_LINE_) + string(" ");
        slog += sfmt + "\n";
        printf("%s", slog.data());

        spath = get_application_path(1) + string("runlog") + PATH_SEPARATOR;
        sdate = get_system_time(4);
        sfile = spath + "runlog_" + sdate + ".txt";
        if (!file_exist(sfile.data())) { break; }

        //g_logmutex.lock();
        fp = fopen(sfile.data(), "ab");
        if (fp)
        {
            fwrite(slog.data(), 1, slog.size(), fp);
            fclose(fp); fp = NULL;
        }
        //g_logmutex.unlock();

        curdate = get_system_time(4);
        if (olddate != curdate)
        {
            olddate = curdate;
            mu_del_log(spath, "*.txt", 7); // Only 7 log files are retained
        }

    } while (0);
    free_malloc(&pbuf);
}

void write_error_log(const char *p_FILE_, int n_LINE_, string strlog, int flag)
{
    bool bexist = false;
    string slog, spath, sdate, stime, sfile, scmd;
    static string olddate = "20000101", curdate = "";
    FILE *fp = NULL;

    stime = get_system_time(11);
    slog = stime + string(" ") + p_FILE_ + string(" ") + to_string(n_LINE_) + string(" ");
    slog += strlog + "\n";
    printf("%s", slog.data());

    spath = get_application_path(1) + string("runlog") + PATH_SEPARATOR;
    if (!file_exist(spath.data()))
    {
        if (flag != 0)
        {
            if (!create_path(spath.data())) { goto theEnd; }
        }
    }
    sdate = get_system_time(4);
    sfile = spath + "runlog_" + sdate + ".txt";
    bexist = file_exist(sfile.data());
    if (!bexist)
    {
        if (flag == 0) { goto theEnd; }
        sfile = spath + "runlog_" + sdate + "_.txt";
        bexist = file_exist(sfile.data());
    }

    //g_logmutex.lock();
    fp = fopen(sfile.data(), "ab");
    if (fp)
    {
        fwrite(slog.data(), 1, slog.size(), fp);
        fclose(fp); fp = NULL;
    }
    //g_logmutex.unlock();

    scmd = "chmod 777 " + sfile;
    #ifndef _WIN32
        if (!bexist && getuid() == 0) { run_cmd(scmd); }
    #endif
    curdate = get_system_time(4);
    if (olddate != curdate)
    {
        olddate = curdate;
        mu_del_log(spath, "*.txt", 7); // Only 7 log files are retained
    }

theEnd:
    return;
}

void write_runlog(const char *p_FILE_, int n_LINE_, const char * _Format, ...)
{
    int nlen = 0;
    unsigned long nsize = 0;
    char *pbuf = nullptr;
    string slog, sfmt, spath, sdate, stime, sfile;
    static string olddate = "20000101", curdate = "";
    FILE *fp = NULL;

    do
    {
        va_list args;
        va_start(args, _Format);
        nlen = vsnprintf(nullptr, 0, _Format, args);
        va_end(args);
        pbuf = (char *)malloc(nlen + 1);
        memset(pbuf, 0, nlen + 1);

        va_start(args, _Format);
        vsprintf(pbuf, _Format, args);
        va_end(args);

        sfmt = pbuf;
        stime = get_system_time(11);
        slog = stime + string(" ") + p_FILE_ + string(" ") + to_string(n_LINE_) + string(" ");
        slog += sfmt + "\n";
        printf("%s", slog.data());

        spath = get_application_path(1) + string("runlog") + PATH_SEPARATOR;
        if (!file_exist(spath.data())) { create_path(spath.data()); }
        sdate = get_system_time(4);
        sfile = spath + "runlog_" + sdate + ".txt";
        //g_logmutex.lock();
        // 判断日志文件如果大于20M，则清空重新写入日志内容。
        if (file_exist(sfile.data()))
        {
            nsize = get_file_size(sfile.data());
            if (nsize >= EC_MAX_LOG_SIZE)
            {
                fp = fopen(sfile.data(), "wb");
                if (fp) { fclose(fp); fp = NULL; }
            }
        }
        fp = fopen(sfile.data(), "ab+");
        if (fp)
        {
            fwrite(slog.data(), slog.size(), 1, fp);
            fclose(fp); fp = NULL;
        }
        //g_logmutex.unlock();

        curdate = get_system_time(4);
        if (olddate != curdate)
        {
            olddate = curdate;
            mu_del_log(spath, "*.txt", 7); // Only 7 log files are retained
        }
    } while (0);
    free_malloc(&pbuf);
}

// check file or path is exist or not
bool file_exist(const char * pfilepath)
{
    int nret = 0;
    bool bret = false;
    #ifdef _WIN32
        nret = _access(pfilepath, 0);
    #else
        nret = access(pfilepath, 0);
    #endif // _WIN32
    if (nret == 0) { bret = true; }
    return bret;
}

bool create_path(const char * ppath)
{
    int nret = 0;
    bool bret = false;
    #ifdef WIN32
        nret = _mkdir(ppath);           //Windows mkdir
    #else
        // 20220309 chenzy 创建文件夹不再做降权处理
        //int nuid = getuid();
        string scmd;
        // if (nuid == 0)
        // {
        //     string suser = ""; int npos = 0;
        //     scmd = "w -h";
        //     suser = run_cmd(scmd);
        //     npos = suser.find(' ');
        //     if (npos > 0) { suser = suser.substr(0, npos); }
        //     scmd = string("sudo --user=") + suser + string(" mkdir -p -m 775 ") + (char *)ppath;
        // }
        // else
        // {
        //     scmd = string("mkdir -p -m 775 ") + (char *)ppath;
        // }
        scmd = string("mkdir -p ") + (char *)ppath;
        run_cmd(scmd);
        // 文件夹创建完成后，再做降权处理
        scmd = string("chmod 777 ") + (char *)ppath;
        run_cmd(scmd);
    #endif
    if (nret == 0) { bret = true; }
    return bret;
}

//split string
vector<string> str_split(const string srcstr, const string pattern)
{
    vector<string> result_ved;
    string::size_type last_pos = 0;
    string::size_type pos = srcstr.find_first_of(pattern, last_pos);
    string sret = "";
    while (string::npos != pos)
    {
        sret = srcstr.substr(last_pos, pos - last_pos);
        result_ved.push_back(sret);
        last_pos = pos + pattern.size();
        pos = srcstr.find_first_of(pattern, last_pos);
    }
    sret = srcstr.substr(last_pos, srcstr.size() - last_pos);
    result_ved.push_back(sret);
    return result_ved;
}

// Get millisecond time difference
long get_ms_diff()
{
    long utime = 0;
    double ctime = 0;
    static double stime = 0;

    #ifdef _WIN32
        static double dbase = 0;
        LARGE_INTEGER cpuFreq;
        LARGE_INTEGER strTime;
        LARGE_INTEGER endTime;
        if (stime == 0)
        {
            QueryPerformanceFrequency(&cpuFreq);
            dbase = (double)cpuFreq.QuadPart;
            QueryPerformanceCounter(&strTime);
            stime = (double)strTime.QuadPart;
        }
        QueryPerformanceCounter(&endTime);
        ctime = (double)(endTime.QuadPart - stime);
        ctime = ctime *1000.0f;
        utime = (long)(ctime / dbase);
        stime = (double)endTime.QuadPart;
    #else
        struct timespec ts, te;
        if (stime == 0)
        {
            clock_gettime(CLOCK_MONOTONIC, &ts);
            stime = (double)(ts.tv_sec * 1000 + (ts.tv_nsec / 1000000));
        }
        clock_gettime(CLOCK_MONOTONIC, &te);
        ctime = (double)(te.tv_sec * 1000 + (te.tv_nsec / 1000000));
        utime = (long)(ctime - stime);
        stime = ctime;
#endif

    return utime;
}

// linux C++ execute the shell script command and get the return information
string run_cmd(string strcmd)
{
    int nsize = 1024;
    char pbuf[1024] = {0};
    FILE *fp = nullptr;
    string sret = "";

    do
    {
        #ifdef _WIN32
            fp = _popen(strcmd.data(), "r");
        #else
            fp = popen(strcmd.data(), "r");
        #endif
        if (fp == nullptr) { break; }
        memset(pbuf, 0, nsize);
        while (fgets(pbuf, sizeof(pbuf), fp))
        {
            sret += pbuf;
            memset(pbuf, 0, nsize);
        }
        #ifdef _WIN32
            _pclose(fp);
        #else
            pclose(fp);
        #endif
    } while (0);

    nsize = (int)sret.size();
    if (nsize > 0 && sret[nsize - 1] == '\n') // linux
    {
        sret = sret.substr(0, nsize - 1);
    }

    return sret;
}

bool is_rootrun()
{
    bool bret = false;
    #ifndef _WIN32
        if (geteuid() == 0) { bret = true; }
    #endif // !_WIN32
    return bret;
}

int get_selfinf(string &curpid, string &appname, string &apppath)
{
    int nret = 0, npos = 0, pid = 0;
    char strProcessPath[1024] = {0};
    string strpath = "";
    #ifndef _WIN32
        pid = getpid();
        if (readlink("/proc/self/exe", strProcessPath, 1024) > 0)
        {
            strpath = strProcessPath;
            npos = strpath.find_last_of('/');
            curpid = to_string(pid);
            appname = strpath.substr(npos + 1, strpath.size() - npos - 1);
            apppath = strpath.substr(0, npos + 1);
        }
    #endif // !_WIN32

    return nret;
}

string& str_replace(string &str, const string &old_value, const string &new_value)
{
    for(string::size_type pos(0); pos!=string::npos; pos+=new_value.length())
    {
        if( (pos=str.find(old_value,pos))!=string::npos )
            str.replace(pos,old_value.length(),new_value);
        else break ;
    }
    return str;
}

string get_plattype()
{
    string sret = "";
    #ifdef _WIN64
        sret = "win64";
    #else
        #ifdef _WIN32
            sret = "win32";
        #else
            string scmd = "arch";
            sret = run_cmd(scmd);
            if ((int)sret.find("x86_64") != -1) { sret = "x86"; }
            else if ((int)sret.find("aarch64") != -1) { sret = "arm"; }
            else if ((int)sret.find("mips64") != -1) { sret = "mips"; }
            else if ((int)sret.find("loongarch64") != -1) { sret = "loong"; }
        #endif // _WIN32
    #endif // _WIN64
    return sret;
}

int str_find(string psrc, string pdst)
{
    int nret = -1;
    string strsrc = psrc, strdst = pdst;
    transform(strsrc.begin(), strsrc.end(), strsrc.begin(), ::tolower);
    transform(strdst.begin(), strdst.end(), strdst.begin(), ::tolower);
    nret = (int)strsrc.find(strdst);
    return nret;
}

// 用于通讯协议中的大端模式的int与buf之间的转换
int int_buf_trans(int &intval, unsigned char *pbuf, int bytecnt, bool int2buf)
{
    unsigned long  nval4 = 0;
    unsigned short nval2 = 0;
    if (int2buf)
    {
        if (bytecnt == 4)
        {
            nval4 = (unsigned long)intval;
            pbuf[0] = (unsigned char)(nval4 >> 24);
            pbuf[1] = (unsigned char)(nval4 >> 16);
            pbuf[2] = (unsigned char)(nval4 >> 8);
            pbuf[3] = (unsigned char)(nval4 >> 0);
        }
        else if (bytecnt == 2)
        {
            nval2 = (unsigned short)intval;
            pbuf[0] = (unsigned char)(nval2 >> 8);
            pbuf[1] = (unsigned char)(nval2 >> 0);
        }
    }
    else
    {
        if (bytecnt == 4)
        {
            nval4 = nval4 + (unsigned long)(pbuf[0] << 24);
            nval4 = nval4 + (unsigned long)(pbuf[1] << 16);
            nval4 = nval4 + (unsigned long)(pbuf[2] << 8);
            nval4 = nval4 + (unsigned long)(pbuf[3] << 0);
        }
        else if (bytecnt == 2)
        {
            nval4 = nval4 + (unsigned long)(pbuf[0] << 8);
            nval4 = nval4 + (unsigned long)(pbuf[1] << 0);
        }
        intval = (int)nval4;
    }

    return 0;
}

// 计算两个日期时间之间的时间差。dhms_flag：d-天,h-时,m-分,s-秒
double dtimediff(string dhms_flag, string sdtime, string edtime)
{
    int nsy = 0, nsm = 0, nsd = 0, nsh = 0, nsmi = 0, nss = 0;
    int ney = 0, nem = 0, ned = 0, neh = 0, nemi = 0, nes = 0;
    struct tm st = { 0 };
    struct tm et = { 0 };
    double seconds, dret = 0;

    sscanf(sdtime.data(), "%04d-%02d-%02d %02d:%02d:%02d", &nsy, &nsm, &nsd, &nsh, &nsmi, &nss);
    sscanf(edtime.data(), "%04d-%02d-%02d %02d:%02d:%02d", &ney, &nem, &ned, &neh, &nemi, &nes);
    st.tm_year = nsy - 1900; st.tm_mon = nsm; st.tm_mday = nsd; st.tm_hour = nsh; st.tm_min = nsmi; st.tm_sec = nss;
    et.tm_year = ney - 1900; et.tm_mon = nem, et.tm_mday = ned; et.tm_hour = neh; et.tm_min = nemi; et.tm_sec = nes;
    seconds = difftime(mktime(&et), mktime(&st));   //转换结构体为time_t,利用difftime,计算时间差

    if (dhms_flag[0] == 'd' || dhms_flag[0] == 'D') { dret = seconds / 86400; }     //返回天数差
    else if (dhms_flag[0] == 'h' || dhms_flag[0] == 'H') { dret = seconds / 3600; } //返回小时数差
    else if (dhms_flag[0] == 'm' || dhms_flag[0] == 'M') { dret = seconds / 60; }   //返回分钟数差
    else if (dhms_flag[0] == 's' || dhms_flag[0] == 'S') { dret = seconds; }        //返回秒数差

    return dret;
}

string get_temppath()
{
    string sret = "";
    #ifdef _WIN32
        long nret = 0;
        char chpath[200] = { 0 };
        nret = GetTempPath(200, chpath);
        sret = chpath;
    #else
        sret = "/tmp/";
    #endif
    return sret;
}

void imgdata_vertflip(unsigned char *psrcimg, int nimgwid, int nimghig, int ncolgry, unsigned char *pdstimg)
{
    int i = 0, nhig = nimghig / 2, nline = nimgwid;
    int spos = 0, epos = 0;
    unsigned char *pdstbuf = psrcimg;
    unsigned char *pline = nullptr;

    if (ncolgry == 0) { nline = nline * 3; }
    if (pdstimg != nullptr) { pdstbuf = pdstimg; }
    pline = (unsigned char *)malloc(nline + 1);
    for (i = 0; i < nhig; i++)
    {
        spos = i * nline; epos = (nimghig - 1 - i) * nline;
        memcpy(pline, psrcimg + spos, nline);
        memcpy(pdstbuf + spos, psrcimg + epos, nline);
        memcpy(pdstbuf + epos, pline, nline);
    }
    if (pline) { free(pline); pline = nullptr; }
}

bool mu_open_mutex(const char *pmutexname, void ** phandle)
{
    bool bret = false;
    #if _WIN32
        void * hMutex = NULL;
        hMutex = OpenMutex(MUTEX_ALL_ACCESS, TRUE, pmutexname);
        if (hMutex == NULL)
        {
            hMutex = CreateMutex(NULL, FALSE, pmutexname);
            if (hMutex != NULL)
            {
                bret = true;
                *phandle = hMutex;
            }
        }
        else
        {
            CloseHandle(hMutex);
        }
    #endif // _WIN32

    return bret;
}

void mu_free_mutex(void ** phandle)
{
    #if _WIN32
        if (*phandle != NULL)
        {
            ReleaseMutex(*phandle);     //free control or mutex
            CloseHandle(*phandle);      //free handle
            *phandle = NULL;
        }
    #endif // _WIN32
}

string gen_guidstr()
{
    string sret = "";
    #ifdef _WIN32
        long nret = 0; char chbuf[64] = { 0 };
        GUID sguid; string str2 = "";

        nret = CoCreateGuid(&sguid);
        if (nret != 0) { return sret; }
        sprintf_s(chbuf, sizeof(chbuf),
            "%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X",
            sguid.Data1, sguid.Data2, sguid.Data3,
            sguid.Data4[0], sguid.Data4[1], sguid.Data4[2], sguid.Data4[3],
            sguid.Data4[4], sguid.Data4[5], sguid.Data4[6], sguid.Data4[7]);
        sret = chbuf;
    #else
    #endif // _WIN32

    return sret;
}

// 读取文本文件，直接返回文件内容
string mu_read_txtfile(string strfile)
{
    int nsize = 0;
    FILE *fp = NULL;
    char * pbuf = nullptr;
    string sret = "";

    if (!file_exist(strfile.data())) { return sret; }
    nsize = get_file_size(strfile.data());
    pbuf = (char *)malloc(nsize + 1);
    if (!pbuf) { return sret; }
    memset(pbuf, 0, nsize + 1);
    fp = fopen(strfile.data(), "rb");
    if (!fp) { return (0); }
    nsize = (int)fread(pbuf, 1, nsize, fp);
    if (fp) { fclose(fp); fp = NULL; }
    sret = pbuf;
    if (pbuf) { free(pbuf); pbuf = nullptr; }
    return sret;
}

// 既可以执行DOS命令，又可以实现输出重定向，同时不显示控制台窗口。
int mu_myexec(const char * cmd, int wait_time_sec, string &strret)
{
    int nret = 0;
    string tempfile = "", scmd = "", sret = "";

    tempfile = get_application_path(1) + string("mu_myexec_temp.txt");
    #ifdef _WIN32
        PROCESS_INFORMATION pi;
        STARTUPINFO si;
        unsigned long flags = CREATE_NO_WINDOW;
        HANDLE hdl = nullptr;

        SECURITY_ATTRIBUTES sa;
        sa.nLength = sizeof(sa);
        sa.lpSecurityDescriptor = NULL;
        sa.bInheritHandle = TRUE;

        hdl = CreateFile(tempfile.data(),
            FILE_APPEND_DATA,
            FILE_SHARE_WRITE | FILE_SHARE_READ,
            &sa,
            CREATE_ALWAYS,
            FILE_ATTRIBUTE_NORMAL,
            NULL);
        ZeroMemory(&pi, sizeof(PROCESS_INFORMATION));
        ZeroMemory(&si, sizeof(STARTUPINFO));
        si.cb = sizeof(STARTUPINFO);
        si.dwFlags |= STARTF_USESTDHANDLES;
        si.wShowWindow = 0;
        si.hStdInput = NULL;
        si.hStdError = NULL;
        si.hStdOutput = hdl;

        nret = CreateProcess(NULL, (LPSTR)cmd, NULL, NULL, TRUE, flags, NULL, NULL, &si, &pi);
        WaitForSingleObject(pi.hProcess, -1 == wait_time_sec ? INFINITE : wait_time_sec * 1000);

        CloseHandle(hdl);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        sret = mu_read_txtfile(tempfile);
        strret = sret;
        scmd = string("del /s /q ") + tempfile;
        sret = run_cmd(scmd);
    #endif // _WIN32

    return nret;
}

// ============================================================================
// windows 系统任务相关操作
// Task_Name: 系统任务名称
// App_File： 任务执行的应用程序文件名(含路径)
// Interval_Minute: 0-开机启动任务， >0-定时任务时间间隔分钟数。
// Opt_Flag: 操作标识。0: 删除，1: 添加，2：查询
// ============================================================================
int mu_systask(string Task_Name, string App_File, int Interval_Minute, systask_opt_flag Opt_Flag)
{
    int nret = 0;
    string scmd = "", spara = "", sret = "";

    #ifdef _WIN32
        scmd = "schtasks";
        do
        {
            if (Opt_Flag == systask_opt_flag::task_del)
            {
                // 删除系统任务
                spara = string(" /delete /f /tn \"") + Task_Name + string("\"");
                ShellExecute(0, "open", scmd.data(), spara.data(), "", 0);
            }
            else if (Opt_Flag == systask_opt_flag::task_qry)
            {
                // 查询系统任务
                spara = string(" /query /tn \"") + Task_Name + string("\"");
                ShellExecute(0, "open", scmd.data(), spara.data(), "", 0);
            }
            else if (Opt_Flag == systask_opt_flag::task_add)
            {
                if (!file_exist(App_File.data())) { nret = -3; break; }
                // 添加系统任务
                if (Interval_Minute <= 0)
                {
                    // 开机启动任务
                    //spara = string(" /create /ru system /sc onstart /tn \"");
                    // 20220610 chenzy 用 /ru system 运行的程序，有界面的不会显示界面，去掉此选项，增加 /it 选项
                    // 20220613 chenzy 将开机启动任务条件由系统启动改为用户登录。因为windows的快速开机启动机制中，软件
                    // 关机，只是睡眠，再开机时，不会触发开机启动任务。
                    spara = string(" /create /it /rl HIGHEST /sc onlogon /tn \"");
                    spara += Task_Name + string("\" /tr \"") + App_File + string("\"");
                }
                else
                {
                    // 定时系统任务，时间间隔为 Interval_Minute 分钟
                    //spara = string(" /create /ru system /sc minute /mo ") + to_string(Interval_Minute) + string(" /tn \"");
                    // 20220610 chenzy 用 /ru system 运行的程序，有界面的不会显示界面，去掉此选项，增加 /it 选项
                    spara = string(" /create /it /rl HIGHEST /sc minute /mo ") + to_string(Interval_Minute) + string(" /tn \"");
                    spara += Task_Name + string("\" /tr \"") + App_File + string("\"");
                }
                ShellExecute(0, "open", scmd.data(), spara.data(), "", 0);
            }

        } while (0);
    #endif // _WIN32

    return nret;
}

int mu_file_cnt(const string dirPath, const string filter, string &retfiles)
{
    int nFileNum = 0;
    string curpath, strfind;

    curpath = dirPath;
    if (curpath[curpath.size() - 1] != PATH_SEPARATOR) { curpath += PATH_SEPARATOR; }
    strfind = curpath + filter;

#ifdef _WIN32
    intptr_t nhdl = 0, nret = 0;
    struct _finddata_t fileinfo;

    retfiles = "";
    nhdl = (intptr_t)_findfirst(strfind.data(), &fileinfo);
    if (nhdl == -1) { return 0; }
    if (0 != strcmp(fileinfo.name, "..") && (_A_SUBDIR != fileinfo.attrib))
    {
        nFileNum++;
        retfiles += curpath + fileinfo.name;
    }
    while (true)
    {
        nret = _findnext(nhdl, &fileinfo);
        if (nret != 0) { break; }   // nret = -1
        if (0 != strcmp(fileinfo.name, "..") && (_A_SUBDIR != fileinfo.attrib))
        {
            nFileNum++;
            if (retfiles != "") { retfiles += ","; }
            retfiles += curpath + fileinfo.name;
        }
    }

    _findclose(nhdl);
#else
    int i = 0;
    string sret = "", scmd = "";
    vector <string> filelist;

    scmd = string("ls ") + strfind + " -ltr | grep ^[^d] | awk '{print $9}'";
    sret = run_cmd(scmd);
    if (sret != "")
    {
        filelist = str_split(sret, "\n");
        nFileNum = filelist.size();
        for (i = 0; i < nFileNum; i++)
        {
            if (i > 0) { retfiles += ","; }
            retfiles += filelist.at(i);
        }
    }

#endif
    return nFileNum;
}

int mu_del_log(string path, string filter, int savecnt)
{
    int ncnt = 0, i = 0;
    string scmd = "", sret = "", sfile = "";
    string sfiles = "";
    vector <string> sarry;

    ncnt = mu_file_cnt(path, filter, sfiles);
    if (ncnt <= savecnt) { return 0; }
    sarry = str_split(sfiles, ",");
    ncnt = ncnt - savecnt;
    for (i=0; i<ncnt; i++)
    {
        sfile = sarry.at(i);
        #ifdef _WIN32
            remove(sfile.data());
        #else
            scmd = string("rm ") + sfile;
            run_cmd(scmd);
        #endif
    }
    return ncnt;
}

void mu_gen_rule_file()
{
    #ifndef _WIN32
        // for eyecool finger device operate power
        int npid = 0;
        static bool bret = false;
        FILE *fp = NULL;
        const char * pfile = "/etc/udev/rules.d/70-libusb.rules";
        char pbuf[1024] = {0};

        if (bret) { return; }
        bret = true;
        npid = geteuid();
        if (npid != 0) { return; }  // not administrator run
        if (access(pfile, 0) == 0) { return; }   // the rules file has been exist.
        strcat(pbuf, "# EyeCool usb devices");
        strcat(pbuf, "\nATTRS{idVendor}==\"735f\",MODE=\"0666\",OWNER=\"user\",GROUP=\"user\"");
        strcat(pbuf, "\n# All usb devices");
        strcat(pbuf, "\nKERNEL==\"sg*\",MODE=\"0666\"");
        strcat(pbuf, "\nKERNEL==\"sd*\",MODE=\"0666\"");

        fp = fopen(pfile, "wb");
        if (!fp) { return; }
        fwrite(pbuf, 1, strlen(pbuf), fp);
        if (fp) { fclose(fp); fp = NULL; }
    #endif // !_WIN32
}

string mu_int2str(int nval)
{
    char chbuf[100] = {0};
    string sret = "";
    sprintf(chbuf, "%d", nval);
    sret = chbuf;
    return sret;
}

// 获得文件的版本信息(一般指Windows下的可执行文件exe或动态库dll或linux下的动态库so文件)
string mu_get_file_version(string libfile)
{
    string strVer;
    #ifdef _WIN32
        unsigned long dwVerInfoSize = 0;
        unsigned long dwVerHnd = 0;
        char  *pBuf;
        char  pver[200] = { 0 };
        VS_FIXEDFILEINFO   *pVsInfo;
        unsigned   int   iFileInfoSize = sizeof(VS_FIXEDFILEINFO);
        dwVerInfoSize = GetFileVersionInfoSize(libfile.data(), NULL);//将版本信息资源读入缓冲区

        if (dwVerInfoSize)
        {
            pBuf = new char[dwVerInfoSize];
            if (GetFileVersionInfo(libfile.data(), dwVerHnd, dwVerInfoSize, pBuf))//获得生成文件使用的代码页及文件版本
            {
                struct LANGANDCODEPAGE
                {
                    unsigned short wLanguage;
                    unsigned short wCodePage;
                }*lpTranslate;

                if (VerQueryValue(pBuf, _T("\\VarFileInfo\\Translation"), (void**)&lpTranslate, &iFileInfoSize))
                {
                    unsigned int version_len = 0;
                    if (VerQueryValue(pBuf, _T("\\"), (void**)&pVsInfo, &version_len))
                    {
                        sprintf(pver, "%d.%d.%d.%d", HIWORD(pVsInfo->dwFileVersionMS),
                            LOWORD(pVsInfo->dwFileVersionMS),
                            HIWORD(pVsInfo->dwFileVersionLS),
                            LOWORD(pVsInfo->dwFileVersionLS));
                        strVer = pver;
                    }
                }
            }
            delete pBuf;
        }
    #else
        // 20220509 chenzy 此处仅适用于eyecool定义的版本信息。使用strings命令，通过标志 string_version 来获得版本信息
        string scmd;
        scmd = "strings " + libfile + " | grep string_";
        scmd += scmd + "version | awk '{print $2}'";
        strVer = run_cmd(scmd);
    #endif // _WIN32
    return strVer;
}

string mu_get_dstfile_frompath(const string dirPath, const string filter)
{
    int ncnt = 0;
    string sret = "", sfiles = "";
    vector <string> sarry;

    ncnt = mu_file_cnt(dirPath, filter, sfiles);
    if (ncnt >= 1)
    {
        // 20220729 chenzy 如果匹配到多个目标文件，则取最后一个
        sarry = str_split(sfiles, ",");
        sret = sarry[sarry.size() - 1];
    }
    return sret;
}