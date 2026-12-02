/* Test-only register storage. Not used by Keil. */
#ifndef TEST_LPC17XX_H
#define TEST_LPC17XX_H
#include <stdint.h>
#define __packed
enum { TIMER0_IRQn, USB_IRQn };
extern unsigned int irq_enabled[2];
extern uint32_t SystemCoreClock;
void SystemCoreClockUpdate(void);
void NVIC_EnableIRQ(int n);
void NVIC_DisableIRQ(int n);
void NVIC_ClearPendingIRQ(int n);
void NVIC_SetPriority(int n, int p);
typedef struct {
  volatile uint32_t ADCR;
  volatile uint32_t ADGDR;
} Mock_ADC;
extern Mock_ADC mock_ADC;
#define LPC_ADC (&mock_ADC)
typedef struct {
  volatile uint32_t DACR;
} Mock_DAC;
extern Mock_DAC mock_DAC;
#define LPC_DAC (&mock_DAC)
typedef struct {
  volatile uint32_t PINSEL1;
  volatile uint32_t PINSEL3;
  volatile uint32_t PINSEL4;
} Mock_PINCON;
extern Mock_PINCON mock_PINCON;
#define LPC_PINCON (&mock_PINCON)
typedef struct {
  volatile uint32_t PCLKSEL0;
  volatile uint32_t PCONP;
} Mock_SC;
extern Mock_SC mock_SC;
#define LPC_SC (&mock_SC)
typedef struct {
  volatile uint32_t IR;
  volatile uint32_t MCR;
  volatile uint32_t MR0;
  volatile uint32_t PR;
  volatile uint32_t TCR;
} Mock_TIM0;
extern Mock_TIM0 mock_TIM0;
#define LPC_TIM0 (&mock_TIM0)
typedef struct {
  volatile uint32_t USBClkCtrl;
  volatile uint32_t USBClkSt;
  volatile uint32_t USBCmdCode;
  volatile uint32_t USBCmdData;
  volatile uint32_t USBCtrl;
  volatile uint32_t USBDMAIntEn;
  volatile uint32_t USBDMAIntSt;
  volatile uint32_t USBDMARClr;
  volatile uint32_t USBDevIntClr;
  volatile uint32_t USBDevIntEn;
  volatile uint32_t USBDevIntSt;
  volatile uint32_t USBEoTIntClr;
  volatile uint32_t USBEoTIntSt;
  volatile uint32_t USBEpDMADis;
  volatile uint32_t USBEpDMAEn;
  volatile uint32_t USBEpInd;
  volatile uint32_t USBEpIntClr;
  volatile uint32_t USBEpIntEn;
  volatile uint32_t USBEpIntSt;
  volatile uint32_t USBMaxPSize;
  volatile uint32_t USBNDDRIntClr;
  volatile uint32_t USBNDDRIntSt;
  volatile uint32_t USBReEp;
  volatile uint32_t USBRxData;
  volatile uint32_t USBRxPLen;
  volatile uint32_t USBSysErrIntClr;
  volatile uint32_t USBSysErrIntSt;
  volatile uint32_t USBTxData;
  volatile uint32_t USBTxPLen;
  volatile uint32_t USBUDCAH;
} Mock_USB;
extern Mock_USB mock_USB;
#define LPC_USB (&mock_USB)
#endif
