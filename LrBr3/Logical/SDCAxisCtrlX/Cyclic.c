
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _CYCLIC ProgramCyclic(void)
{
    gAxis01_EncIf.iLifeCnt++;
    gAxis01_DrvIf.iLifeCnt++;
    gAxis01_DiDoIf.iLifeCntDriveEnable++;
    gAxis01_DiDoIf.iLifeCntDriveReady++;
    gAxis01_DiDoIf.iLifeCntNegHwEnd++;
    gAxis01_DiDoIf.iLifeCntPosHwEnd++;
    gAxis01_DiDoIf.iLifeCntReference++;
    
    gAxis01_EncIf.iActTime = (INT)AsIOTimeCyclicStart();
    
    gAxis01_DiDoIf.iPosHwEnd = axis_X.endswitch_a_reached;
    gAxis01_DiDoIf.iNegHwEnd = axis_X.endswitch_b_reached;
    
    if (coil_powered == 1) 
    {
        coil_pwm_value = 32767;
        if (!Already_Homed)
        {
            // Движение в сторону датчика
            if (gAxis01_DiDoIf.iPosHwEnd)
            {
                // Если доехали до датчика - останавливаемся и сбрасываем счетчик
                coil_pwm_value = 0;
                fb_regulator.e = 0;
                FB_Regulator(&fb_regulator);
                axis_X.u = 0;
                if (k == 0)
                {
                    axis_X.reset_counter = 1;
                    k = 1;
                }
                else
                {
                    axis_X.reset_counter = 0;
                    k++;
                }

                FB_Axis(&axis_X);
                
                if (k >= 200)
                {
                    Already_Homed = 1;
                    k = 0;
                }
            }
            else
            {
                axis_X.reset_counter = 0;
                fb_regulator.e = (gAxis01_DrvIf.oSetPos * 10.0) - axis_X.speed;
                FB_Regulator(&fb_regulator);
                axis_X.u = fb_regulator.u;
                FB_Axis(&axis_X);
            }
        }
        else
        {
            axis_X.reset_counter = 0;
            if (posEnable && !posEnableRight)
            {
                if (!gAxis01_DiDoIf.iNegHwEnd)
                {
                    gAxis01_DrvIf.oSetPos = -10000;
                }
                else
                {
                    gAxis01_DrvIf.oSetPos = 0;
                }
            }
            else if (posEnableRight && !posEnable)
            {
                if (!gAxis01_DiDoIf.iPosHwEnd)
                {
                    gAxis01_DrvIf.oSetPos = 10000;
                }
                else
                {
                    gAxis01_DrvIf.oSetPos = 0;
                }
            }
            else // Ни одна кнопка или обе кнопки нажаты
            {
                gAxis01_DrvIf.oSetPos = 0;  // Стоим
            }
            // Рассчитываем ошибку и подаем на регулятор
            fb_regulator.e = (gAxis01_DrvIf.oSetPos * 10) - axis_X.speed;
            FB_Regulator(&fb_regulator);
            axis_X.u = fb_regulator.u;
            FB_Axis(&axis_X);
        }
    }
    else 
    {
        // Если тумблер выключен - полная остановка
        coil_pwm_value = 0;
        gAxis01_DrvIf.oSetPos = 0;
        
        fb_regulator.e = 0;
        FB_Regulator(&fb_regulator);
        axis_X.u = 0;
        axis_X.reset_counter = 0;
        FB_Axis(&axis_X);
        Already_Homed = 0;
        k = 0;
    }
}
