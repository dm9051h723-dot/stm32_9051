
#ifndef ADAU1647_H
#define ADAU1647_H

#include "GPIO/GPIO.h"

#ifdef	__cplusplus
extern "C" {
#endif

typedef enum ADAU1647_Zone_Index_t
{
  ADAU1647_Zone_Index_0 = 0,
  ADAU1647_Zone_Index_1,
  ADAU1647_Zone_Index_2,
  ADAU1647_Zone_Index_3,
  ADAU1647_Zone_Index_4,
  ADAU1647_Zone_Index_5,
  ADAU1647_Zone_Index_6,
  ADAU1647_Zone_Index_7,
  ADAU1647_Zone_Index_MAX,
}ADAU1647_Zone_Index;

extern void ADAU1647_Init(void);

int ADAU1647_Set_Zone_Volume(ADAU1647_Zone_Index index, uint8_t volume);
void ADAU1647_Set_Peaking_EQ(ADAU1647_Zone_Index index, float fc, float gain_db, float Q);
void ADAU1647_Set_Low_Shelf_EQ(ADAU1647_Zone_Index index, float fc, float gain_db);
void ADAU1647_Set_High_Shelf_EQ(ADAU1647_Zone_Index index, float fc, float gain_db);
void ADAU1647_Set_EQ_Low_Pass(ADAU1647_Zone_Index index, float fc);
void ADAU1647_Set_EQ_High_Pass(ADAU1647_Zone_Index index, float fc);

#ifdef  __cplusplus
}
#endif // __cplusplus

#endif //ADAU1647_H