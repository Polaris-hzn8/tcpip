/**
 * @author: luochenhao
 * @email: lch2022fox@163.com
 * @time: Sat 23 May 2026 21:01:03 CST
 * @brief: 公共头文件
 */

// #include <time.h>
// #include <stdio.h>
// #include <stdlib.h>	
#include <stdint.h>

static const char loopback_ip[] = "127.0.0.1";
// 系统硬件配置 不同网卡配置，共2块网卡
//////////////////////////////////////////////////////////////////
// static const char netdev0_ip[] = "192.168.74.2";
// static const char netdev0_gw[] = "192.168.74.1";
// static const char friend0_ip[] = "192.168.74.3";
// 收发数据包网卡
// VMware Network Adapter
// VMnet1
static const char netcard1_phy_ip[] = "192.168.121.1";
static const char netcard1_mask[] = "255.255.255.0";
static const uint8_t netcard1_hwaddr[] = {0x00, 0x50, 0x56, 0xc0, 0x00, 0x01};
// VMnet8
static const char netcard8_phy_ip[] = "192.168.159.1";
static const char netcard8_mask[] = "255.255.255.0";
static const uint8_t netcard8_hwaddr[] = {0x00, 0x50, 0x56, 0xc0, 0x00, 0x08};
// WiFi
static const char netcard_wifi_phy_ip[] = "192.168.110.244";
static const char netcard_wifi_mask[] = "255.255.255.0";
static const uint8_t netcard_wifi_hwaddr[] = {0x98, 0xBD, 0x80, 0xAA, 0xE3, 0x7B};

//////////////////////////////////////////////////////////////////
// static const char netdev0_ip[] = "10.0.3.16";
// static const char netdev0_gw[] = "10.0.3.2";
// static const char friend0_ip[] = "10.0.3.15";
// static const char netdev0_phy_ip[] = "192.168.74.1";
// static const char netdev0_mask[] = "255.255.255.0";
// static const uint8_t netdev0_hwaddr[] = {0x00, 0x50, 0x56, 0xc0, 0x00, 0x11};
//////////////////////////////////////////////////////////////////
// static const char netdev1_ip[] = "10.0.2.200";
// static const char netdev1_gw[] = "10.0.2.2";
// static const char netdev1_phy_ip[] = "192.168.254.1";
// static const char friend1_ip[] = "10.0.2.2";
// static const char netdev1_mask[] = "255.255.255.0";
// static const uint8_t netdev1_hwaddr[] = {0x00, 0x50, 0x56, 0xc0, 0x00, 0x22};
//////////////////////////////////////////////////////////////////
