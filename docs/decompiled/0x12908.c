// sub_12908 @ 0x12908 size 0x50
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_12908(_DWORD *a1, unsigned int a2, int a3)
{
  int result; // eax
  unsigned int v4; // edx

  result = -1073741823;
  if ( a1 == nullptr || a2 == 0 )
    goto LABEL_5;
  if ( (a3 & a1[4]) != 0 )
  {
    result = -1073741808;
LABEL_5:
    a1[7] = 0;
    return result;
  }
  v4 = a1[7];
  if ( v4 != 0 )
  {
    if ( v4 < a2 )
    {
      result = -1073741789;
      goto LABEL_5;
    }
    if ( a1[8] == 0 )
      goto LABEL_5;
    return 0;
  }
  else
  {
    a1[7] = a2;
    return -2147483643;
  }
}

