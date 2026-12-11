//-----------------------------------------------------------------------------
#ifdef REMAP_PA11
  #define _REMAP_PA11_MASK  SYSCFG_CFGR1_PA11_RMP
#else
  #define _REMAP_PA11_MASK  0
#endif

#ifdef REMAP_PA12
  #define _REMAP_PA12_MASK  SYSCFG_CFGR1_PA12_RMP
#else
  #define _REMAP_PA12_MASK  0
#endif
//-----------------------------------------------------------------------------
void remap_init(void)
{

#if defined(REMAP_PA11) || defined(REMAP_PA12)
  SYSCFG->CFGR1 |= _REMAP_PA11_MASK | _REMAP_PA12_MASK;
#endif
}
//-----------------------------------------------------------------------------
