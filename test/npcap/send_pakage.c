/**
 * @author: luochenhao
 * @email: lch2022fox@163.com
 * @time: Sun 10 May 2026 18:42:15 CST
 * @brief: 利用npcap操作网卡发送和接收数据包
 */

#include <stdio.h>
#include <pcap/pcap.h>
#include <unique_tcp/platform/sys_plat.h>

int main(void) {
  // 打开网卡
  pcap_t* pcap = pcap_device_open(netdev0_phy_ip, netdev0_hwaddr);
  if (!pcap) {
    printf("pcap_device_open failed\n");
    sys_sleep(10 * 1000);
    return 1;
  }
  // 发送数据包
  while (pcap) {
    static int counter = 0;
    static uint8_t buffer[1024] = {0};
    memset(buffer, 0, sizeof(buffer));
    plat_printf("send packet %d\n", counter++);
    // 填充数据
    for (int i = 0; i < sizeof(buffer); i++) {
      buffer[i] = i;
    }
    // 发送数据包
    if (pcap_inject(pcap, buffer, sizeof(buffer)) != 0) {
      printf("pcap_inject failed %s.\n", pcap_geterr(pcap));
      break;
    }
    sys_sleep(1000);
  }
  // 关闭网卡
  pcap_close(pcap);
  sys_sleep(10 * 1000);
  return 0;
}
