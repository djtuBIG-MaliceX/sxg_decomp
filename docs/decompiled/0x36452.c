// sub_36452 @ 0x36452 size 0x3d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_36452@<al>(int a1@<eax>, int a2@<edx>, int a3@<ecx>, unsigned __int8 a4)
{
  int v4; // ecx
  int v5; // eax
  unsigned int v6; // eax

  LOWORD(a3) = *(unsigned __int8 *)(a1 + 18);
  v4 = a3 - 64;
  if ( (_WORD)v4 != 0 )
  {
    if ( (__int16)v4 <= 0 )
    {
      LOWORD(a1) = a4;
      v6 = -36 * v4 * a1;
    }
    else
    {
      LOWORD(a2) = a4;
      v6 = 36 * v4 * (128 - a2);
    }
    return v6 >> 7;
  }
  else
  {
    LOBYTE(v5) = 0;
  }
  return v5;
}

