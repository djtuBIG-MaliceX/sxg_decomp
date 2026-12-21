// __twoToTOS @ 0x14320 size 0x15
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
long double __usercall _twoToTOS@<st0>(long double a1@<st0>)
{
  long double v1; // rt0

  v1 = rint(a1);
  return __FSCALE__(__F2XM1__(-(v1 - a1)) + 1.0, v1);
}

