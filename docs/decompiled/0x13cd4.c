// __CIpow @ 0x13cd4 size 0x1b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
double __usercall _CIpow@<st0>(unsigned __int64 x@<st0>, double y@<st1>)
{
  start(x, HIDWORD(x), LODWORD(y), HIDWORD(y));
  return y;
}

