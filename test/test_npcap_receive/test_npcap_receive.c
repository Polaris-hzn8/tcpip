/**
 * @author: luochenhao
 * @email: lch2022fox@163.com
 * @time: Sun 10 May 2026 18:42:15 CST
 * @brief: 利用npcap操作网卡接收数据包修改后并回发
 */

#include <stdio.h>
#include <string.h>
#include <pcap/pcap.h>
#include <unique_tcp/platform/sys_plat.h>
#include "../common.h"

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

  // 从网卡中读取收据并在修改后回发
  while (pcap) {
    static int counter = 0;
    plat_printf("begin test:%d.\n", counter++);

    // 接收缓冲区初始化
    static uint8_t recv_buffer[1024] = {0};
    for (int i = 0; i < sizeof(recv_buffer); ++i) {
      recv_buffer[i] = i;
    }

    // 1.网卡中接收数据
    const uint8_t* pkt_data = NULL;
    struct pcap_pkthdr* pkt_hdr;
    if (pcap_next_ex(pcap, &recv_buffer, &pkt_data) != 1) {
      continue;
    }

    int recv_len = (pkt_hdr->len > sizeof(recv_buffer))
        ? sizeof(recv_buffer)
        : pkt_hdr->len;

    // 2.将从网卡中读取的数据拷贝到缓冲区中 并进行修改
    plat_memcpy(recv_buffer, pkt_data, recv_len);
    recv_buffer[0] = 8;
    recv_buffer[1] = 8;
    recv_buffer[2] = 8;
    recv_buffer[3] = 8;

    // 3.回发数据包
    int ret = pcap_inject(pcap, recv_buffer, recv_len);
    if (ret < 0) {
      plat_printf("pcap_inject failed\n");
      plat_printf("  return value: %d (bytes sent, negative means error)\n", ret);
      plat_printf("  buffer size: %d bytes\n", (int)sizeof(recv_buffer));
      plat_printf("  error: %s\n", pcap_geterr(pcap));
      break;
    }

    plat_printf("send packet %d: %s\n", counter, recv_buffer);
    sys_sleep(1000);
  }
  
  // 关闭网卡
  pcap_close(pcap);
  sys_pause();
  return 0;
}
