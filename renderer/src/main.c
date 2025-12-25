#include "xparameters.h"
#include "xil_cache.h"
#include "xil_printf.h"
#include "xaxivdma.h"
#include "xvtc.h"
#include "renderer_3d_hw.h"
#include "renderer_3d_shapes.h"
#include <stdint.h>
#include <math.h>

#define VDMA_DEV_ID   XPAR_AXIVDMA_0_DEVICE_ID
#define FB0_ADDR      0x81000000u
#define FRAME_WIDTH   (640u)
#define H_LINES       (480u)
#define VDMA_BYTES_PER_BEAT (4u)
#define W_BYTES       (FRAME_WIDTH * VDMA_BYTES_PER_BEAT)
#define STRIDE        (((W_BYTES) + 255u) & ~255u)
#define VDMA_BASE     XPAR_AXIVDMA_0_BASEADDR
#define FRAME_BYTES   (STRIDE * H_LINES)
#define FB1_ADDR      (FB0_ADDR + FRAME_BYTES)
#define FB2_ADDR      (FB1_ADDR + FRAME_BYTES)

static inline u32 vdma_mm2s_status(void);
static inline void vdma_mm2s_clear_ioc(void);
static XAxiVdma AxiVdma;

static inline void RDWR_ABS_WR(u32 off, u32 val) { Xil_Out32(VDMA_BASE + off, val); }
static inline u32  RDWR_ABS_RD(u32 off) { return Xil_In32(VDMA_BASE + off); }

static inline u32 vdma_mm2s_status(void) { return RDWR_ABS_RD(0x04u); }
static inline void vdma_mm2s_enable_ioc_irq(void) {
  XAxiVdma_IntrEnable(&AxiVdma, XAXIVDMA_IXR_COMPLETION_MASK, XAXIVDMA_READ);
}
static inline void vdma_mm2s_clear_ioc(void) { RDWR_ABS_WR(0x04u, XAXIVDMA_IXR_COMPLETION_MASK); }

static void vdma_mm2s_start(void)
{
  XAxiVdma_Config *Cfg = XAxiVdma_LookupConfig(VDMA_DEV_ID);
  XAxiVdma_CfgInitialize(&AxiVdma, Cfg, Cfg->BaseAddress);

  XAxiVdma_Reset(&AxiVdma, XAXIVDMA_READ);
  while (XAxiVdma_ResetNotDone(&AxiVdma, XAXIVDMA_READ)) {}
  XAxiVdma_WriteReg(AxiVdma.BaseAddr, XAXIVDMA_SR_OFFSET, 0xFFFFFFFFu);

  XAxiVdma_DmaSetup ReadCfg;
  memset(&ReadCfg, 0, sizeof(ReadCfg));
  ReadCfg.VertSizeInput      = H_LINES;
  ReadCfg.HoriSizeInput      = W_BYTES;
  ReadCfg.Stride             = STRIDE;
  ReadCfg.FrameDelay         = 0;
  ReadCfg.EnableCircularBuf  = 0;
  ReadCfg.EnableSync         = 0;
  ReadCfg.PointNum           = 0;
  ReadCfg.EnableFrameCounter = 0;
  ReadCfg.FixedFrameStoreAddr = 0;

  XAxiVdma_DmaConfig(&AxiVdma, XAXIVDMA_READ, &ReadCfg);

  UINTPTR bufs[3] = { (UINTPTR)FB0_ADDR, (UINTPTR)FB1_ADDR, (UINTPTR)FB2_ADDR };
  XAxiVdma_DmaSetBufferAddr(&AxiVdma, XAXIVDMA_READ, bufs);
  XAxiVdma_DmaStart(&AxiVdma, XAXIVDMA_READ);
  XAxiVdma_StartParking(&AxiVdma, 0, XAXIVDMA_READ);

  xil_printf("VDMA MM2S started.\r\n");
}

static void vdma_s2mm_start(void)
{
  XAxiVdma_DmaSetup WriteCfg;
  UINTPTR bufs[3];

  XAxiVdma_Reset(&AxiVdma, XAXIVDMA_WRITE);
  while (XAxiVdma_ResetNotDone(&AxiVdma, XAXIVDMA_WRITE)) {}
  Xil_Out32(VDMA_BASE + 0x34u, 0xFFFFFFFFu);

  memset(&WriteCfg, 0, sizeof(WriteCfg));
  WriteCfg.VertSizeInput      = H_LINES;
  WriteCfg.HoriSizeInput      = W_BYTES;
  WriteCfg.Stride             = STRIDE;
  WriteCfg.FrameDelay         = 0;
  WriteCfg.EnableCircularBuf  = 0;
  WriteCfg.EnableSync         = 0;
  WriteCfg.PointNum           = 0;
  WriteCfg.EnableFrameCounter = 0;
  WriteCfg.FixedFrameStoreAddr = 0;

  XAxiVdma_DmaConfig(&AxiVdma, XAXIVDMA_WRITE, &WriteCfg);

  bufs[0] = (UINTPTR)FB0_ADDR;
  bufs[1] = (UINTPTR)FB1_ADDR;
  bufs[2] = (UINTPTR)FB2_ADDR;

  XAxiVdma_DmaSetBufferAddr(&AxiVdma, XAXIVDMA_WRITE, bufs);
  XAxiVdma_DmaStart(&AxiVdma, XAXIVDMA_WRITE);
  XAxiVdma_StartParking(&AxiVdma, 0, XAXIVDMA_WRITE);

  xil_printf("VDMA S2MM started.\r\n");
}

int main(void) {
  Xil_ICacheEnable();
  Xil_DCacheEnable();
  
  xil_printf("\r\n=== 3D Hardware Renderer ===\r\n");

  XVtc vtc;
  XVtc_Config *vtc_cfg = XVtc_LookupConfig(XPAR_V_TC_0_DEVICE_ID);
  XVtc_CfgInitialize(&vtc, vtc_cfg, vtc_cfg->BaseAddress);
  XVtc_RegUpdateEnable(&vtc);
  XVtc_EnableGenerator(&vtc);
  XVtc_Enable(&vtc);
  xil_printf("VTC enabled.\r\n");

  xil_printf("\nInitializing renderer...\r\n");
  tri_hw_init();
  tri_hw_set_bg_color(0x00, 0x00, 0x20);

  vdma_mm2s_start();
  vdma_s2mm_start();

  Xil_Out32(VDMA_BASE + 0x04u, 0xFFFFFFFFu);
  Xil_Out32(VDMA_BASE + 0x34u, 0xFFFFFFFFu);
  
  const u32 FRAMES_PER_DEMO = 600;
  const int DEMO_COUNT = 2;
  static int current_demo = 0;
  static int demo_frame_count = 0;
  float time = 0.0f;
  
  while (1) {
    time += 0.05f;
    
    switch (current_demo) {
      case 0:
        demo_rotating_cube(time * 0.3f, time * 0.5f, time * 0.2f, 2.0f);
        break;
      case 1:
        demo_minecraft_steve(time);
        break;
      default:
        demo_rotating_cube(time * 0.3f, time * 0.5f, time * 0.2f, 2.0f);
        break;
    }
    
    tri_hw_wait_frame_done();
    demo_frame_count++;
    
    if (demo_frame_count >= FRAMES_PER_DEMO) {
      demo_frame_count = 0;
      current_demo = (current_demo + 1) % DEMO_COUNT;
      time = 0.0f;
    }
  }
  
  return 0;
}
