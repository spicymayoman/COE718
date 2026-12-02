/* Actual USB functions with flags held ready/not-ready. Does not emulate
 * enumeration, interrupt timing or audible output. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "LPC17xx.h"
#include "../../audio/usbhw.c"
#include "../../audio/usbdmain.c"
Mock_ADC mock_ADC;
Mock_DAC mock_DAC;
Mock_PINCON mock_PINCON;
Mock_SC mock_SC;
Mock_TIM0 mock_TIM0;
Mock_USB mock_USB;
unsigned int irq_enabled[2];
uint32_t SystemCoreClock = 100000000;
uint16_t VolCur;
uint16_t USB_DeviceStatus;
void SystemCoreClockUpdate(void) {}
void USB_ResetCore(void) {}
void NVIC_EnableIRQ(int n) { irq_enabled[n]=1; }
void NVIC_DisableIRQ(int n) { irq_enabled[n]=0; }
void NVIC_ClearPendingIRQ(int n) { (void)n; }
void NVIC_SetPriority(int n, int p) { (void)n; (void)p; }
void (* const USB_P_EP[16])(uint32_t event) = {0};
void USB_SOF_Event(void) {}
void USB_Reset_Event(void) {}
void USB_Suspend_Event(void) {}
void USB_Resume_Event(void) {}
static void ready(void) {
    USB_HWError=0;mock_USB.USBClkSt=0x12;
    mock_USB.USBDevIntSt=CCEMTY_INT|CDFULL_INT|EP_RLZED_INT;
}
int main(void) {
    uint8_t data[8];
    mock_USB.USBClkSt=0;
    audio_start();
    assert(audio_error()==1 && !irq_enabled[USB_IRQn]);
    assert(!irq_enabled[TIMER0_IRQn] && mock_TIM0.TCR==0);
    audio_stop();assert(mock_DAC.DACR==0x8000);
    ready();mock_USB.USBDevIntSt=CCEMTY_INT;
    USB_Init();assert(audio_error()==4);
    ready();mock_USB.USBDevIntSt=0;
    WrCmd(0);assert(audio_error()==2);
    ready();mock_USB.USBDevIntSt=0;
    assert(RdCmdDat(0)==0 && audio_error()==3);
    ready();mock_USB.USBRxPLen=0;
    assert(USB_ReadEP(0,data)==0 && audio_error()==5);
    assert(mock_USB.USBCtrl==0);
    ready();audio_start();
    assert(!audio_error() && irq_enabled[TIMER0_IRQn] && irq_enabled[USB_IRQn]);
    assert(mock_TIM0.TCR==1);
    mock_ADC.ADGDR=0;PotVal=128;Tick=0;DataRun=0;
    TIMER0_IRQHandler();assert(PotVal==128 && mock_TIM0.IR==1);
    mock_ADC.ADGDR=0x8000FFF0;Tick=0;
    TIMER0_IRQHandler();assert(PotVal==248 || PotVal==256);
    audio_stop();assert(!irq_enabled[TIMER0_IRQn] && !irq_enabled[USB_IRQn]);
    assert(!DataRun && mock_TIM0.TCR==0 && mock_DAC.DACR==0x8000);
    ready();audio_start();mock_USB.USBDevIntSt=0;
    audio_stop();assert(audio_error()==2 && !irq_enabled[TIMER0_IRQn]);
    puts("PASS: USB clock/command/data/endpoint/packet timeouts, retry, ADC nonblocking, stop without response");
    return 0;
}

