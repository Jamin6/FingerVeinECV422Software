//templet bin len = 2996  b64 len = 3996
//feature bin len = 25788 b64 len = 34384
//#include "stdafx.h"
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include "multfuncx.h"
#include "getchar_cls.h"
#include "ecfv_define.h"
#include "ecfv_sdk_helper.h"

using namespace std;
using namespace eyecool;

CGetCharCls keyb;
EcfvSdkHelper fvsdk;
// 自定义接口测试
void custom_interface_test();
// 国标接口测试
void natstd_interface_test();

int main(int argc, char *argv[])
{
    int ntype = 0;

    printf("%s %d ----- 默认或命令行参数为0, 测试自定义接口, 命令行参数为1, 测试国标接口 -----\n", __FILENAME__, __LINE__);
    printf("%s %d 测试开始 --------------------------------- \n", __FILENAME__, __LINE__);
    if (argc > 1) { ntype = atoi(argv[1]); }
    if (ntype == 0)
    {
        custom_interface_test();
    }
    else if (ntype == 1)
    {
        natstd_interface_test();
    }
    printf("%s %d 测试结束 --------------------------------- \n", __FILENAME__, __LINE__);
    //getchar();
    return 0;
}

void custom_interface_test()
{
    int i = 0, nret = 0, nlen = 0, dev_idx = 0, match_threshold = 70;
    long stime = 0, ntimeout = 10;
    bool bopen = false;
    char ch = 0;
    char chbuf[200] = { 0 };
    char *pfeatbuf = nullptr;
    char *ptmplbuf = nullptr;
    string libpath, libfile, strver, plattype;

    pfeatbuf = (char *)malloc(BUF_SIZE_MAX);
    ptmplbuf = (char *)malloc(BUF_SIZE_MAX);
    if (!pfeatbuf || !ptmplbuf)
    {
        printf("%s %d 分配内存出错\n", __FILENAME__, __LINE__);
        goto theEnd;
    }
    plattype = get_plattype();
    libpath = get_application_path();
    #ifdef _WIN32
        libfile = libpath + "ecfv_sdk.dll";
    #else
        libfile = libpath + "libecfv_sdk.so";
    #endif // _WIN32
    printf("%s %d libfile = [%s]\n", __FILENAME__, __LINE__, libfile.data());
    if (!file_exist(libfile.data()))
    {
		printf("%s %d ecfv_sdk_lib file is not exist. [%s]\n", __FILENAME__, __LINE__, libfile.data());
        return;
    }
    //加载 SDK 库
    if (!fvsdk.load_lib(libfile.data()))
    {
        printf("%s %d load lib failed. error = [%s]\n", __FILENAME__, __LINE__, fvsdk.get_err_info());
        goto theEnd;
    }
    // SDK 初始化
    nret = fvsdk.fvi_init();
    if (nret < 0)
    {
        printf("%s %d fvi_init failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
        goto theEnd;
    }

    nret = fvsdk.fvi_enum_device();
    printf("%s %d fvi_enum_device. nret = [%d]\n", __FILENAME__, __LINE__, nret);
    if (nret <= 0) { goto theEnd; }

	nret = fvsdk.fvi_get_dev_sn(0, chbuf, nullptr);
	printf("%s %d fvi_get_dev_sn. nret = [%d] sn = [%s]\n", __FILENAME__, __LINE__, nret, chbuf);

    // 获得版本信息
    nret = fvsdk.fvi_get_version(0, chbuf, &nlen);
    printf("%s %d fvi_get_version nret = [%d] nlen = [%d]\n    chbuf = [%s]\n", __FILENAME__, __LINE__, nret, nlen, chbuf);

    nret = fvsdk.fvi_open_device(0);
    printf("%s %d fvi_open_device nret = [%d]\n", __FILENAME__, __LINE__, nret);
    if (nret < 0) { goto theEnd; }
    bopen = true;
    ec_sleep(10);

    printf("%s %d --------------- to start test ---------------\n", __FILENAME__, __LINE__);
    printf("%s %d ----- press q to exit, other to test -----\n", __FILENAME__, __LINE__);
    do
    {
        if (is_timeout(stime, ntimeout) <= 0)
        {
            printf("%s %d %ld 秒之内，没有操作，退出循环测试\n", __FILENAME__, __LINE__, ntimeout);
            break;
        }
        ch = keyb.get_char();
        if (ch == 0) { ec_sleep(10); continue; }
        if (ch == 'q') { break; }
        stime = 0;
        nret = fvsdk.fvi_enroll_template(dev_idx, ptmplbuf, 20);
        if (nret < 0)
        {
			printf("%s %d enroll template failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
            break;
        }
        
        // 等待手指抬起再按下
        printf("%s %d please raise your finger.\n", __FILENAME__, __LINE__);
        do
        {
            nret = fvsdk.fvi_is_press(dev_idx);
            if (nret <= 0) { break; }
            ec_sleep(10);
        } while (1);

        nret = fvsdk.fvi_capture_feature(dev_idx, pfeatbuf, 10);
        if (nret < 0)
        {
			printf("%s %d capture feature failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
            break;
        }
        nret = fvsdk.fvi_match_feature(ptmplbuf, pfeatbuf, match_threshold);
        //nret = fvsdk.fvi_match_feature_ex(ptmplbuf, pfeatbuf, 70);
        if (nret >= 0)
        {
            printf("%s %d match feature success. nret = [%d]\n", __FILENAME__, __LINE__, nret);
        }
        else
        {
			printf("%s %d match feature failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
        }
        
        // 等待手指抬起再按下
        printf("%s %d please raise your finger.\n", __FILENAME__, __LINE__);
        do
        {
            nret = fvsdk.fvi_is_press(dev_idx);
            if (nret <= 0) { break; }
            ec_sleep(10);
        } while (1);

        nret = fvsdk.fvi_capture_feature(dev_idx, pfeatbuf, 10);
        if (nret < 0)
        {
			printf("%s %d capture feature failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
            break;
        }
        nret = fvsdk.fvi_match_feature(ptmplbuf, pfeatbuf, 70);
        //nret = fvsdk.fvi_match_feature_ex(ptmplbuf, pfeatbuf, 70);
        if (nret >= 0)
        {
            printf("%s %d match feature success. nret = [%d]\n", __FILENAME__, __LINE__, nret);
        }
        else
        {
			printf("%s %d match feature failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
        }
        
        // 等待手指抬起再按下
        printf("%s %d please raise your finger.\n", __FILENAME__, __LINE__);
        do
        {
            nret = fvsdk.fvi_is_press(dev_idx);
            if (nret <= 0) { break; }
            ec_sleep(10);
        } while (1);

        nret = fvsdk.fvi_capture_feature(dev_idx, pfeatbuf, 10);
        if (nret < 0)
        {
			printf("%s %d capture feature failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
            break;
        }
        nret = fvsdk.fvi_match_feature(ptmplbuf, pfeatbuf, 70);
        //nret = fvsdk.fvi_match_feature_ex(ptmplbuf, pfeatbuf, 70);
        if (nret >= 0)
        {
            printf("%s %d match feature success. nret = [%d]\n", __FILENAME__, __LINE__, nret);
        }
        else
        {
			printf("%s %d match feature failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
        }
        
        // 等待手指抬起再按下
        printf("%s %d please raise your finger.\n", __FILENAME__, __LINE__);
        do
        {
            nret = fvsdk.fvi_is_press(dev_idx);
            if (nret <= 0) { break; }
            ec_sleep(10);
        } while (1);

        nret = fvsdk.fvi_capture_feature(dev_idx, pfeatbuf, 10);
        if (nret < 0)
        {
			printf("%s %d capture feature failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
            break;
        }
        nret = fvsdk.fvi_match_feature(ptmplbuf, pfeatbuf, 70);
        //nret = fvsdk.fvi_match_feature_ex(ptmplbuf, pfeatbuf, 70);
        if (nret >= 0)
        {
            printf("%s %d match feature success. nret = [%d]\n", __FILENAME__, __LINE__, nret);
        }
        else
        {
			printf("%s %d match feature failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
        }
        
        // 等待手指抬起再按下
        printf("%s %d please raise your finger.\n", __FILENAME__, __LINE__);
        do
        {
            nret = fvsdk.fvi_is_press(dev_idx);
            if (nret <= 0) { break; }
            ec_sleep(10);
        } while (1);

        nret = fvsdk.fvi_capture_feature(dev_idx, pfeatbuf, 10);
        if (nret < 0)
        {
			printf("%s %d capture feature failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
            break;
        }
        nret = fvsdk.fvi_match_feature(ptmplbuf, pfeatbuf, 70);
        //nret = fvsdk.fvi_match_feature_ex(ptmplbuf, pfeatbuf, 70);
        if (nret >= 0)
        {
            printf("%s %d match feature success. nret = [%d]\n", __FILENAME__, __LINE__, nret);
        }
        else
        {
			printf("%s %d match feature failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
        }

        i += 1;
        printf("%s %d 第 [%d] 轮测试结束. ----------------\n", __FILENAME__, __LINE__, i);
        ec_sleep(100);
    } while (true);
    printf("%s %d --------------- the end test ---------------\n", __FILENAME__, __LINE__);

theEnd:
    // 关闭设备
    if (bopen)
    {
        fvsdk.fvi_close_device(0);
        bopen = false;
    }   
    // 释放 SDK
    fvsdk.fvi_free();
    // 卸载 SDK 库
    fvsdk.free_lib();
    // 释放内存
    free_malloc(&pfeatbuf);
    free_malloc(&ptmplbuf);
}

void natstd_interface_test()
{
    int i = 0, nret = 0, nidx = 0, nimgwid = 0, nimghig = 0, nimgResolution = 0;
    unsigned int nfeatlen[2] = { 0,0 };
    long stime = 0, ntimeout = 20, stime1 = 0, ntimeout1 = 10;
    float fscore = 0;
    char ch = 0;
    unsigned char palgver[2] = { 0, 0 };
    unsigned char *pimgraw = nullptr;
    unsigned char *pfeatbuf[2] = { nullptr, nullptr };
    string libpath, libfile, plattype, strver;

    pfeatbuf[0] = (unsigned char *)malloc(BUF_SIZE_MAX);
    pfeatbuf[1] = (unsigned char *)malloc(BUF_SIZE_MAX);
    pimgraw = (unsigned char *)malloc(BUF_SIZE_MAX);
    if (!pfeatbuf[0] || !pfeatbuf[1] || !pimgraw)
    {
		printf("%s %d 分配内存出错\n", __FILENAME__, __LINE__);
        goto theEnd;
    }
    plattype = get_plattype();
    libpath = get_application_path();
    #ifdef _WIN32
        libfile = libpath + "ecfv_sdk.dll";
    #else
        libfile = libpath + "libecfv_sdk.so";
    #endif // _WIN32
    printf("%s %d libfile = [%s]\n", __FILENAME__, __LINE__, libfile.data());
    if (!file_exist(libfile.data()))
    {
        printf("%s %d ecfv_sdk_lib file is not exist. [%s]\n", __FILENAME__, __LINE__, libfile.data());
		printf("%s %d ecfv_sdk_lib file is not exist. [%s]\n", __FILENAME__, __LINE__, libfile.data());
		return;
    }
    //加载 SDK 库
    if (!fvsdk.load_lib(libfile.data()))
    {
        printf("%s %d load lib failed. error = [%s]\n", __FILENAME__, __LINE__, fvsdk.get_err_info());
        goto theEnd;
    }

    // 国标算法类接口初始化
    nret = fvsdk.FV_Init();
    printf("%s %d FV_Init. nret = [%d]\n", __FILENAME__, __LINE__, nret);
    if (nret < 0) { goto theEnd; }
    // 国标设备类接口初始化
    nret = fvsdk.FVDevice_Init();
    printf("%s %d FVDevice_Init. nret = [%d]\n", __FILENAME__, __LINE__, nret);
    if (nret < 0) { goto theEnd; }
    // 获得图像宽高属性
    nret = fvsdk.FVDevice_GetImageSize(&nimgwid, &nimghig);
    printf("%s %d FVDevice_GetImageSize nret = [%d], nimgwid = [%d] nimghig = [%d]\n", __FILENAME__, __LINE__, nret, nimgwid, nimghig);
    // 获得图像分辨率
    nret = fvsdk.FVDevice_GetImageResolution(&nimgResolution);
    printf("%s %d FVDevice_GetImageResolution nret = [%d], nimgResolution = [%d]\n", __FILENAME__, __LINE__, nret, nimgResolution);
    // 获得设备版本信息
    nret = fvsdk.FVDevice_GetVersion();
    printf("%s %d FVDevice_GetVersion nret = [%d]\n", __FILENAME__, __LINE__, nret);

    // 获得算法库版本信息
    nret = fvsdk.FV_GetVersion(palgver);
    printf("%s %d FV_GetVersion nret = [%d] palgver = 0x%02x%02x\n", __FILENAME__, __LINE__, nret, palgver[0], palgver[1]);

	printf("%s %d --------------- to start test ---------------\n", __FILENAME__, __LINE__);
    printf("%s %d ----- press q to exit, other to test -----\n", __FILENAME__, __LINE__);
    do
    {
        if (is_timeout(stime, ntimeout) <= 0)
        {
            printf("%s %d %ld 秒之内，没有操作，则退出循环测试\n", __FILENAME__, __LINE__, ntimeout);
            break;
        }
        ch = keyb.get_char();
        if (ch == 0) { ec_sleep(10); continue; }
        if (ch == 'q') { break; }
		stime = 0; stime1 = 0;

        // 采集第1枚图像并提取特征
        printf("%s %d please press your finger.\n", __FILENAME__, __LINE__);
        do
        {
            if (is_timeout(stime1, ntimeout1) <= 0) { goto theEnd; }
            memset(pimgraw, 0, BUF_SIZE_MAX);
            nret = fvsdk.FVDevice_GetRawData(pimgraw);
            if (nret == 1)
            {
                printf("%s %d capture image success. has a finger. nret = [%d]\n", __FILENAME__, __LINE__, nret);
                break;
            }
            if (nret == -6)
            {
				printf("%s %d capture image failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
                goto theEnd;
            }

            ec_sleep(10);
        } while (true);
        nidx = 0;
        nret = fvsdk.FV_FeatureExtract(0, 99, pimgraw, nimghig, nimgwid, pfeatbuf[nidx], &nfeatlen[nidx]);
        printf("%s %d FV_FeatureExtract %d nret = [%d] featlen = [%d]\n", __FILENAME__, __LINE__, nidx, nret, nfeatlen[nidx]);
        if (nret < 0) { break; }

        // 要求抬起手指，再次按放，这样尽量保证采集的两枚特征不完全一样.
        printf("%s %d please raise your finger.\n", __FILENAME__, __LINE__);
        stime1 = 0;
        do
        {
            if (is_timeout(stime1, ntimeout1) <= 0) { goto theEnd; }
            memset(pimgraw, 0, BUF_SIZE_MAX);
            nret = fvsdk.FVDevice_GetRawData(pimgraw);
            if (nret == -9) { break; }          // 手指已经抬起
            if (nret == -6) { goto theEnd; }    // 抓拍图像失败

            ec_sleep(10);
        } while (true);

        // 采集第2枚图像并提取特征
        printf("%s %d please press your finger.\n", __FILENAME__, __LINE__);
        stime1 = 0;
        do
        {
            if (is_timeout(stime1, ntimeout1) <= 0) { goto theEnd; }
            memset(pimgraw, 0, BUF_SIZE_MAX);
            nret = fvsdk.FVDevice_GetRawData(pimgraw);
            if (nret == 1)
            {
                printf("%s %d capture image success. has a finger. nret = [%d]\n", __FILENAME__, __LINE__, nret);
                break;
            }
            if (nret == -6)
            {
				printf("%s %d capture image failed. nret = [%d]\n", __FILENAME__, __LINE__, nret);
                goto theEnd;
            }

            ec_sleep(10);
        } while (true);
        nidx += 1;
        nret = fvsdk.FV_FeatureExtract(0, 99, pimgraw, nimghig, nimgwid, pfeatbuf[nidx], &nfeatlen[nidx]);
        printf("%s %d FV_FeatureExtract %d nret = [%d] featlen = [%d]\n", __FILENAME__, __LINE__, nidx, nret, nfeatlen[nidx]);
        if (nret < 0) { break; }
        
        // 特征比对
        fscore = 0;
        nret = fvsdk.FV_FeatureMatch(nfeatlen[0], pfeatbuf[0], nfeatlen[1], pfeatbuf[1], &fscore);
        if (fscore >= 70.0)
        {
            printf("%s %d match feature success. nret = [%d] fscore = [%.2f]\n", __FILENAME__, __LINE__, nret, fscore);
        }
        else
        {
			printf("%s %d match feature failed. nret = [%d] fscore = [%.2f]\n", __FILENAME__, __LINE__, nret, fscore);
        }

        i += 1;
        printf("%s %d 第 [%d] 轮测试结束. ----------------\n", __FILENAME__, __LINE__, i);
        ec_sleep(100);
    } while (true);
    printf("%s %d --------------- the end test ---------------\n", __FILENAME__, __LINE__);

theEnd:
    // 释放内存
    free_malloc((char **)&pfeatbuf[0]);
    free_malloc((char **)&pfeatbuf[1]);
    free_malloc((char **)&pimgraw);

    // 释放 SDK
    fvsdk.FVDevice_Close();
    fvsdk.FV_Release();
    // 卸载 SDK 库
    fvsdk.free_lib();
}
