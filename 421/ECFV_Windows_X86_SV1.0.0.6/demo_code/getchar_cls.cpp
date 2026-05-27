// ============================================================================
// 20220110 chenzy 本类的作用：
// 在终端接收键盘是否有输入时，可通过设置超时(tv.tv_usec = 100;)，可避免一直等待下去
// ============================================================================
#ifdef _WIN32
#include <conio.h>
#endif // _WIN32

#include <stdio.h>
#include <stdlib.h>
#include <string>
#include "getchar_cls.h"

using namespace std;

CGetCharCls::CGetCharCls()
{
    m_binit = false;
    init_keyboard();
}

CGetCharCls::~CGetCharCls()
{
    free_keyboard();
}

// ============================================================================

int CGetCharCls::get_char(void)
{
    char ch = 0;
    #ifdef _WIN32
    if (_kbhit())
    {
        ch = _getch();
    }
    #else
        fd_set rfds;
        struct timeval tv;
        int nret = 0;

        FD_ZERO(&rfds);
        FD_SET(0, &rfds);
        tv.tv_sec = 0;
        tv.tv_usec = 100; //设置等待超时时间

                          //检测键盘是否有输入
        nret = select(1, &rfds, NULL, NULL, &tv);
        if (nret > 0) { ch = getchar(); }
    #endif // !_WIN32

    return ch;
}

// ============================================================================

void CGetCharCls::init_keyboard()
{
    #ifndef _WIN32
        int nret = 0;
        if (m_binit == true) { return; }
        string strcmd = "stty raw opost -echo -F /dev/tty >/dev/null 2>&1";
        nret = system(strcmd.data());
        (void)nret;
        m_binit = true;
    #endif // !_WIN32
}
 
void CGetCharCls::free_keyboard()
{
    #ifndef _WIN32
        int nret = 0;
        string strcmd = "stty -raw echo -F /dev/tty >/dev/null 2>&1";
        if (m_binit) { nret = system(strcmd.data()); (void)nret; }
        m_binit = false;
    #endif // !_WIN32
}

