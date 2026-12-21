// sub_27CF1 @ 0x27cf1 size 0x21
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
DWORD sub_27CF1()
{
  if ( sub_16220() == 0 )
    return sub_27CE0().LowPart;
  return __rdtsc();
}

