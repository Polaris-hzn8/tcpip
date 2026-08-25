/**
 * @author: luochenhao
 * @email: lch2022fox@163.com
 * @time: Sun 17 May 2026 13:08:00 CST
 * @brief: 不同操作系统平台的接口
 */

#ifndef SYS_PLAT_H
#define SYS_PLAT_H

#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#ifndef __GNUC__
typedef long ssize_t;
#endif

#ifndef SYS_PLAT_WINDOWS
#define SYS_PLAT_WINDOWS  // SYS_PLAT_WINDOWS
#endif

#if defined(SYS_PLAT_X86OS)

#include "ipc/sem.h"
#include "ipc/mutex.h"
#include "core/task.h"
#include "tools/klib.h"
#include "tools/log.h"

#define SYS_THREAD_INVALID (task_t*)0
#define SYS_SEM_INVALID (sem_t*)0
#define SYS_MUTEX_INVALID (mutex_t*)0

#define plat_strlen kernel_strlen
#define plat_strcpy kernel_strcpy
#define plat_strncpy kernel_strncpy
#define plat_strcmp kernel_strcmp
#define plat_stricmp kernel_stricmp
#define plat_memset kernel_memset
#define plat_memcpy kernel_memcpy
#define plat_memcmp kernel_memcmp
#define plat_sprintf kernel_sprintf
#define plat_vsprintf kernel_vsprintf
#define plat_printf log_printf

typedef uint32_t net_time_t;   // 时间类型
typedef mutex_t* sys_mutex_t;  // 互斥锁
typedef task_t* sys_thread_t;  // 线程
typedef sem_t* sys_sem_t;      // 信号量

#elif defined(SYS_PLAT_WINDOWS)

#include <pcap.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#define WIN32_LEAN_AND_MEAN
#define SYS_THREAD_INVALID (HANDLE)0
#define SYS_SEM_INVALID (HANDLE)0
#define SYS_MUTEX_INVALID (HANDLE)0

#define plat_strlen strlen
#define plat_strcpy strcpy
#define plat_strncpy strncpy
#define plat_strcmp strcmp
#define plat_stricmp _stricmp
#define plat_memset memset
#define plat_memcpy memcpy
#define plat_memcmp memcmp
#define plat_sprintf sprintf
#define plat_vsprintf vsprintf
#define plat_printf printf

typedef DWORD net_time_t;     // 时间类型
typedef HANDLE sys_mutex_t;   // 互斥锁
typedef HANDLE sys_thread_t;  // 线程
typedef HANDLE sys_sem_t;     // 信号量

#elif defined(SYS_PLAT_LINUX) || defined(SYS_PLAT_MAC)

#include <pcap.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/time.h>
#include <semaphore.h>

#define SYS_SEM_INVALID (sys_sem_t)0
#define SYS_MUTEX_INVALID (sys_mutex_t)0
#define SYS_THREAD_INVALID (sys_thread_t)0

#define plat_strlen strlen
#define plat_strcpy strcpy
#define plat_strncpy strncpy
#define plat_strcmp strcmp
#define plat_stricmp strcasecmp
#define plat_memset memset
#define plat_memcpy memcpy
#define plat_memcmp memcmp
#define plat_sprintf sprintf
#define plat_vsprintf vsprintf
#define plat_printf printf

typedef struct timeval net_time_t;  // 时间类型

typedef struct _xsys_sem_t {
  int count;               // 信号量计数
  pthread_cond_t cond;     // 条件变量
  pthread_mutex_t locker;  // 访问C的互斥锁
}* sys_sem_t;

typedef pthread_t sys_thread_t;        // 线程重定义
typedef pthread_mutex_t* sys_mutex_t;  // 互斥信号量

#else
#error "Unkonw platform"
#endif  // Unix/Linux

///////////////////////////////////////////////////////////////////////////////////
// 计数信号量相关：由具体平台实现
sys_sem_t sys_sem_create(int init_count);
void sys_sem_free(sys_sem_t sem);
int sys_sem_wait(sys_sem_t sem, uint32_t ms);
void sys_sem_notify(sys_sem_t sem);
///////////////////////////////////////////////////////////////////////////////////
// 互斥信号量：由具体平台实现
sys_mutex_t sys_mutex_create(void);
void sys_mutex_free(sys_mutex_t mutex);
void sys_mutex_lock(sys_mutex_t mutex);
void sys_mutex_unlock(sys_mutex_t mutex);
int sys_mutex_is_valid(sys_mutex_t mutex);
///////////////////////////////////////////////////////////////////////////////////
// 线程相关：由具体平台实现
typedef void (*sys_thread_func_t)(void* arg);
sys_thread_t sys_thread_create(sys_thread_func_t entry, void* arg);
void sys_thread_exit(int error);
void sys_sleep(int ms);
sys_thread_t sys_thread_self(void);
///////////////////////////////////////////////////////////////////////////////////
// 时间相关函数
void sys_time_curr(net_time_t* time);
int sys_time_goes(net_time_t* pre);
void sys_pause();
void sys_plat_init(void);
///////////////////////////////////////////////////////////////////////////////////
// PCAP网卡驱动函数封装
int pcap_find_device(const char* ip, char* name_buf);
int pcap_show_list(void);
pcap_t* pcap_device_open(const char* ip, const uint8_t* mac_addr);
///////////////////////////////////////////////////////////////////////////////////

#endif  // SYS_PLAT_H
