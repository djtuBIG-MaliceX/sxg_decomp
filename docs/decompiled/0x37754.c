// sub_37754 @ 0x37754 size 0x3d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __userpurge sub_37754@<ax>(__int16 a1@<ax>, int a2)
{
  int v2; // eax
  int v3; // eax

  LOWORD(v2) = a1 - 64;
  if ( (_WORD)v2 != 0 )
  {
    v2 = (__int16)v2;
    if ( (__int16)v2 <= 0 )
    {
      LOWORD(v2) = (unsigned __int8)byte_4FA18[-(__int16)v2];
      v3 = a2 * v2;
      LOWORD(v3) = BYTE1(v3);
      return -v3;
    }
    else
    {
      LOWORD(v2) = (unsigned __int8)((unsigned __int16)(a2 * (unsigned __int8)byte_4FA18[(__int16)v2]) >> 8);
    }
  }
  else
  {
    LOWORD(v2) = 0;
  }
  return v2;
}

