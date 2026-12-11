//---------------------------------------------------------------------------
#ifndef _HKSYS_I2C_DRV_G030_H
#define _HKSYS_I2C_DRV_G030_H

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#define I2C_TCLK_SM 250 // 250 ns
#define I2C_TCLK_FM 125 // 125 ns

#define I2C_TSDADEL_SM 500   // ns
#define I2C_TSCLDEL_SM 1250  //

#define I2C_TSDADEL_FM 375   //
#define I2C_TSCLDEL_FM 500   //

#define I2C_TSDADEL_FMP 0    //
#define I2C_TSCLDEL_FMP 250  //

#define I2C_TSCLL_10K 50000  //
#define I2C_TSCLH_10K 49000  //

#define I2C_TSCLL_100K 5000  //
#define I2C_TSCLH_100K 4000  //

#define I2C_TSCLL_400K 1250  //
#define I2C_TSCLH_400K 500   //

#define I2C_TSCLL_1000K 500  //
#define I2C_TSCLH_1000K 250  //

#define I2C_PRE_SM (CLK_APB_FREQ/1000*I2C_TCLK_SM/1000000)
#define I2C_PRE_FM (CLK_APB_FREQ/1000*I2C_TCLK_FM/1000000)

#define I2C_SYM_LEN_10KHZ   1400 // us
#define I2C_SYM_LEN_100KHZ  140  // us
#define I2C_SYM_LEN_400KHZ  30   // us
#define I2C_SYM_LEN_1000KHZ 14   // us

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif // _HKSYS_I2C_DRV_F030_H
//---------------------------------------------------------------------------
