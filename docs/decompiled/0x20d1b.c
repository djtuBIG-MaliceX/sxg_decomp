// sub_20D1B @ 0x20d1b size 0x6d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
double __userpurge sub_20D1B@<st0>(__int16 a1@<ax>, char a2)
{
  unsigned __int16 v2; // ax
  __int16 v3; // cx
  unsigned __int16 v4; // ax
  double v5; // st7
  double result; // st7

  v2 = a1 & 0x3FF;
  if ( a2 == 2 )
  {
    v3 = v2 >> 7;
    v4 = v2 & 0x7F;
    if ( v3 == 7 )
      v5 = 0.0078125;
    else
      v5 = (double)(1 << v3) * 0.00000023841858f;
    return v5 * (double)v4;
  }
  else
  {
    if ( v2 > 0x200u )
      v2 |= 0xFC00u;
    result = (double)(__int16)v2 * 0.001953125;
    if ( a2 == 1 )
      return result * 4.0;
  }
  return result;
}

