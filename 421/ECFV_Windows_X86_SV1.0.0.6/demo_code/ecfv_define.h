#ifndef __ECFV_DEFINE_H__
#define __ECFV_DEFINE_H__

// ============================================================================
// error code define
#define ECFV_SUCC		0					/* 操作成功 */
#define ECFV_FAIL		-1					/* 操作失败 */
#define ECFV_ERRO		-2					/* 校验错误 */
#define ECFV_PARA		-3					/* 参数错误 */
#define ECFV_EMPT		-4					/* 空特征库 */
#define ECFV_NOFP		-5					/* 未按或孬 */
#define ECFV_NSAM		-6					/* 值不相关 */
#define ECFV_NMAT		-7					/* 值不匹配 */
#define ECFV_NMEM		-8					/* 内存不足 */
#define ECFV_FLSH		-9					/* 有闪存错 */
#define ECFV_NODV		-10					/* 传感器错 */
#define ECFV_TOLV		-11					/* 请抬起手 */
#define ECFV_NSUP		-12					/* 不支持令 */
#define ECFV_TMOT		-13					/* 操作超时 */
#define ECFV_BUSY		-14					/* 我很忙啊 */
#define ECFV_NLNK		-15					/* 设备断开 */
#define ECFV_LESS		-16					/* 特点过少 */
#define ECFV_CNCL		-17					/* 取消操作 */
#define ECFV_FILE		-18					/* 文件错误 */
#define ECFV_NLIC		-19					/* 未初始化 */
// ============================================================================

#define ECFV_IMG_WID    		640
#define ECFV_IMG_HIG    		480
#define ECFV_IMG_RAW_SIZE		(ECFV_IMG_WID*ECFV_IMG_HIG)
#define ECFV_IMG_BMP_SIZE		(ECFV_IMG_RAW_SIZE + 1078)
#define ECFV_IMG_BMP_DPI		500     // 19685
#define ECFV_FEAT_MAX_SIZE		50000
#define ECFV_TMPL_BIN_SIZE		2996
#define ECFV_FEAT_BIN_SIZE		25788
#define ECFV_TMPL_B64_SIZE		(((ECFV_TMPL_BIN_SIZE+2)/3)*4)
#define ECFV_FEAT_B64_SIZE		(((ECFV_FEAT_BIN_SIZE+2)/3)*4)
#define ECFV_MATCH_THRESHOLD	70
#define ECFV_SAMESRC_THRESHOLD	60

#define ECFV_FEATURE_TIMEOUT	10
#define ECFV_template_TIMEOUT	30
#define ECFV_DEV_VPID			"735f:1202,735f:5101"
#define ECFV_DEV_DESC			"EyeCool ECV421"
#define ECFV_MAX_DEV_NUM		10

#define EC_BIO_NAME         	"eyecool_fingervein"
#define EC_BIO_FULL_NAME    	"EyeCool Finger vein: EyeCool ECV421"

#define BUF_SIZE_1K   			1024
#define BUF_SIZE_4K   			(4*1024)
#define BUF_SIZE_MAX    		(1024*1024)

#define TAG_TYPE        		0x02    //device type
#define TAG_FIRMVER        		0x03    //firm version
#define TAG_SN              	0x04    //SN
#define TAG_DATE       			0x05    //produce date
#define TAG_MANU       			0x06    //manufacturer name
#define TAG_CENT_POS        	0x07    //indow center position 4 bytes，2 byte is x，2 byte is y
#define TAG_CRC             	0xFF    //CRC check

#ifndef ECCALLBACK
#ifdef _WIN32
#define ECCALLBACK __stdcall
#else
#define ECCALLBACK
#endif
#endif // !ECCALLBACK

/**
  * @brief 回调函数。用于注册模板或采集特征的过程事件信息
  * @param event_id [in]        事件id
  * @param event_msg [in]       事件消息
  * @param puser_context [in]    用户定义的上下文参数
  * @return void
  */
typedef void (ECCALLBACK *ecbio_callback_hint)(int event_id, const char * event_msg, void * puser_context);

// ============================================================================
typedef enum _Event_Type
{
	ENROLL_START = 0,
	ENROLL_SUCC,
	ENROLL_FAIL,
	ENROLL_ERROR,
	ENROLL_CANCEL,
	ENROLL_TIMEOUT,
	CAPTURE_START,
	CAPTURE_SUCC,
	CAPTURE_FAIL,
	CAPTURE_ERROR,
	CAPTURE_CANCEL,
	CAPTURE_TIMEOUT,
	PRESS_FINGER,
	RAISE_FINGER,
	MATCH_SUCC,
	MATCH_FAIL,
}EventTypePri;

typedef enum
{
    EVT_PRESS = 1000,
    EVT_RAISE,

}EcEventType;

// ============================================================================
typedef struct _vapis_version
{
	char *vendor;               // 厂商代码
	char *lib_version;          // 当前 lib 库的版本
	char *release_date;         // yyyy-MM-dd HH:mm:ss 格式
	int bio_type;               // 支持的生物类型
	char *tmpl_version;         // 模板格式版本
	int max_tmpl_size;          // 最大模板大小
	char *feature_version;      // 特征格式版本
	int max_feature_size;       // 最大特征大小
	char *extra_version_info;   // 厂商预留信息
} Vapis_Version;

// typedef struct _vapis_version
// {
// 	char vendor[32];               // 厂商代码
// 	char lib_version[32];          // 当前 lib 库的版本
// 	char release_date[32];         // yyyy-MM-dd HH:mm:ss 格式
// 	int bio_type;               // 支持的生物类型
// 	char tmpl_version[32];         // 模板格式版本
// 	int max_tmpl_size;          // 最大模板大小
// 	char feature_version[32];      // 特征格式版本
// 	int max_feature_size;       // 最大特征大小
// 	char extra_version_info[64];   // 厂商预留信息
// } Vapis_Version;

typedef struct _Image
{
    unsigned char *image_data;
    int image_size;
} Image;
// ============================================================================

#endif  //__ECFV_DEFINE_H__