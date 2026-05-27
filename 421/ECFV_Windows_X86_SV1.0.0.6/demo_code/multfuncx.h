#pragma once

#include <string>
#include <cstring>
#include <vector>

#ifndef PATH_SEPARATOR
    #ifdef _WIN32
        #define PATH_SEPARATOR '\\'
    #else
        #define PATH_SEPARATOR '/'
    #endif  // _WIN32
#endif // !PATH_SEPARATOR
#ifndef __FILENAME__
    #define __FILENAME__ (strrchr(__FILE__, PATH_SEPARATOR) ? strrchr(__FILE__, PATH_SEPARATOR) + 1 : __FILE__)
#endif // !__FILENAME__

#define EC_OUTPUT_LOG(fmt, ...) write_log_fileEx(__FILENAME__, __LINE__, fmt, ##__VA_ARGS__);
#define EC_OUTERR_LOG(strlog, flag) write_error_log(__FILENAME__, __LINE__, strlog, flag);
#define EC_LOGEXX(fmt, ...) write_runlog(__FILENAME__, __LINE__, fmt, ##__VA_ARGS__);

enum systask_opt_flag
{
    task_del = 0,
    task_add = 1,
    task_qry = 2
};

using namespace std;

long is_timeout(long &nstim, int timout);
long is_timeout_ms(long &nstim, long timout);
long get_millisecond();
string get_module_path(int flag = 1);
string get_application_path(int flag = 1);
string get_self_name();
string get_system_time(int nflag);
string str_format(const char * _Format, ...);
string str_to_lower(string str);
string str_to_upper(string str);
string str_trim(string srcstr);

int HexStrToByteAry(string sHex, unsigned char * pdstbuf, int * pdstlen, char chsplit = 0);
string BytesToHexStr(unsigned char * psrcbuf, int nsrclen, char chsplit = 0);

void free_malloc(char **pbuf);
void ec_sleep(int nms);

void play_sound(string sndfile, int nflag = 1);
int  get_file_size(const char * pfile_name);
int  read_file(const char * pfile_name, void * pbuf, int nsize);
int  write_file(const char * pfile_name, void * pbuf, int nsize, int nAdd = 0);
void write_log_file(string strLog);
void write_log_fileEx(const char *p_FILE_, int n_LINE_, const char * _Format, ...);
void write_error_log(const char *p_FILE_, int n_LINE_, string strlog, int flag);
void write_runlog(const char *p_FILE_, int n_LINE_, const char * _Format, ...);
bool file_exist(const char * pfilepath);
bool create_path(const char * ppath);
vector<string> str_split(const string str, const string pattern);
long get_ms_diff(); // 相邻两次调用此函数之间的毫秒时间差
string run_cmd(string strcmd);
bool is_rootrun();
int get_selfinf(string &curpid, string &appname, string &apppath);
string& str_replace(string &str, const string &old_value, const string &new_value);
string get_plattype();
int str_find(string psrc, string pdst);
int int_buf_trans(int &intval, unsigned char *pbuf, int bytecnt, bool int2buf);
double dtimediff(string dhms_flag, string sdtime, string edtime);
string get_temppath();
void imgdata_vertflip(unsigned char *psrcimg, int nimgwid, int nimghig, int ncolgry = 0, unsigned char *pdstimg = nullptr);
bool mu_open_mutex(const char *pmutexname, void ** phandle);    //create process mutex
void mu_free_mutex(void ** phandle);                            //free   process mutex
string gen_guidstr();
string mu_read_txtfile(string strfile);
int mu_myexec(const char * cmd, int wait_time_sec, string &strret);
int mu_systask(string Task_Name, string App_File, int Interval_Minute, systask_opt_flag Opt_Flag);
//int mu_file_cnt(string path, string filter);
int mu_file_cnt(const string dirPath, const string filter, string &retfiles);
int mu_del_log(string path, string filter, int savecnt);
void mu_gen_rule_file();
string mu_int2str(int nval);
string mu_get_file_version(string strFile);
string mu_get_dstfile_frompath(const string dirPath, const string filter);