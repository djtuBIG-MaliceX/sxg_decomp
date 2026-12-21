// sub_36194 @ 0x36194 size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_36194(_WORD *a1)
{
  __int16 v1; // ax
  __int16 v2; // cx
  __int16 result; // ax

  v1 = a1[37];
  if ( v1 == (__int16)0x8000 )
    goto LABEL_6;
  a1[35] += v1;
  v2 = a1[35];
  if ( v1 < 0 )
  {
    if ( v2 <= (__int16)a1[36] )
LABEL_6:
      sub_36057((int)a1);
  }
  else if ( v2 >= (__int16)a1[36] )
  {
    goto LABEL_6;
  }
  result = (__int16)a1[35] >> 2;
  a1[14] = result;
  return result;
}

