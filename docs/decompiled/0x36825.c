// sub_36825 @ 0x36825 size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_36825(_WORD *a1)
{
  __int16 v1; // ax
  __int16 v2; // cx
  __int16 result; // ax

  v1 = a1[32];
  if ( v1 == (__int16)0x8000 )
    goto LABEL_6;
  a1[30] += v1;
  v2 = a1[30];
  if ( v1 < 0 )
  {
    if ( v2 <= (__int16)a1[31] )
LABEL_6:
      sub_36529((int)a1);
  }
  else if ( v2 >= (__int16)a1[31] )
  {
    goto LABEL_6;
  }
  result = (__int16)a1[30] >> 2;
  a1[29] = result;
  return result;
}

