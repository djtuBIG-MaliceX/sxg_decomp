// sub_36CB1 @ 0x36cb1 size 0x30
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_36CB1(_BYTE *a1)
{
  unsigned __int8 v1; // cl
  unsigned __int8 v2; // dl

  v1 = a1[12];
  v2 = a1[11];
  if ( v1 > v2 )
    goto LABEL_2;
  if ( v1 >= v2 )
  {
    if ( a1[16] == 1 )
    {
LABEL_2:
      a1[14] = 1;
      return 1;
    }
    return 0;
  }
  else
  {
    a1[14] = 0;
    return 2;
  }
}

