
#include <bur/plctypes.h>
#include <string.h>
#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT ProgramInit(void)
{
    gAxis01_HW.EncIf1_Typ = ncSDC_ENC16;
    gAxis01_HW.DiDoIf_Typ = ncSDC_DIDO;
    gAxis01_HW.DrvIf_Typ = ncSDC_DRVSERVO16;
    
    strcpy(gAxis01_HW.EncIf1_Name, "gAxis01_EncIf");
    strcpy(gAxis01_HW.DrvIf_Name, "gAxis01_DrvIf");
    strcpy(gAxis01_HW.DiDoIf_Name, "gAxis01_DiDoIf");
    
    gAxis01_EncIf.iEncOK = 1;
    gAxis01_DrvIf.iDrvOK = 1;
    gAxis01_DrvIf.iStatusEnable = 1;
    gAxis01_DiDoIf.iDriveReady = 1;
    
    fb_regulator.dt = 0.002;
    fb_regulator.k_i = 0.16;
    fb_regulator.k_p = 0.0064;
    fb_regulator.max_abs_value = 24.0;
    
    pwm_period = 200;
    
    Already_Homed = 0;
    coil_powered = 0;
}
