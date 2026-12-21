// sub_3C062 @ 0x3c062 size 0x57
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_3C062@<eax>(int a1@<eax>, int a2@<ecx>, unsigned __int8 a3, unsigned __int8 a4)
{
  if ( a4 != 0 && (_BYTE)a1 != 0 )
  {
    LOWORD(a2) = (unsigned __int8)a2;
    if ( (a1 & 0x80u) != 0 )
    {
      a1 = a2 + (__int16)((char)a1 * a3) / (int)a4;
      if ( (a1 & 0x8000u) != 0 )
        a1 = 0;
    }
    else
    {
      a1 = a2 + (__int16)((char)a1 * a3) / (int)a4;
      if ( (__int16)a1 > 127 )
        a1 = 127;
    }
  }
  else
  {
    LOWORD(a1) = (unsigned __int8)a2;
  }
  return a1 - 64;
}

