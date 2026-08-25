/**
 * @author: luochenhao
 * @email: lch2022fox@163.com
 * @time: Sun 10 May 2026 18:42:15 CST
 * @brief: 利用npcap操作网卡发送数据包
 */

#include <stdio.h>
#include <string.h>
#include <pcap/pcap.h>
#include <unique_tcp/platform/sys_plat.h>
#include "../common.h"

/*
利用npcap操作网卡发送数据包
1. 打开网卡：pcap_device_open
2. 循环发送数据包：pcap_inject
3. 关闭网卡：pcap_close
*/

int main() {
  char ipaddr[1024] = {0};
  uint8_t macaddr[6] = {0};  // MAC地址固定为6字节
  strncpy(ipaddr, netcard8_phy_ip, sizeof(ipaddr) - 1);
  memcpy(macaddr, netcard8_hwaddr, sizeof(macaddr));

  // 打开网卡
  pcap_t* pcap = pcap_device_open(ipaddr, macaddr);
  if (!pcap) {
    plat_printf("pcap_device_open failed, ipaddr: %s\n", ipaddr);
    sys_pause();
    return 1;
  }
  plat_printf("pcap_device_open success, ipaddr: %s\n", ipaddr);

  // 发送数据包
  int counter = 0;
  const int max_packets = 15;
  while (counter < max_packets) {
    // 填充数据
    char buffer[64] = {0};
    memset(buffer, 0, sizeof(buffer));
    snprintf(buffer, sizeof(buffer), "hello world %d", counter + 1);

    // 获取实际数据长度
    size_t data_len = strlen(buffer);

    // 发送数据包
    int ret = pcap_inject(pcap, buffer, data_len);  // 只发送实际数据长度
    if (ret < 0) {
      plat_printf("pcap_inject failed\n");
      plat_printf("  return value: %d (bytes sent, negative means error)\n", ret);
      plat_printf("  buffer size: %d bytes\n", (int)sizeof(buffer));
      plat_printf("  error: %s\n", pcap_geterr(pcap));
      break;
    }
    counter++;
    plat_printf("send packet[%d]: buffer[%s], data_len[%d], ret[%d]\n",
        counter, buffer, data_len, ret);
    sys_sleep(1000);
  }

  // 关闭网卡
  pcap_close(pcap);
  sys_pause();
  return 0;
}