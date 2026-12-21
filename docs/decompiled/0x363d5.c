// sub_363D5 @ 0x363d5 size 0x3c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_363D5@<al>(int a1@<eax>, int a2@<edx>, int a3@<ecx>, unsigned __int8 a4)
{
  int v4; // ecx
  int v5; // eax
  int v6; // ecx
  unsigned int v7; // eax

  LOWORD(a3) = *(unsigned __int8 *)(a1 + 19);
  v4 = a3 - 64;
  if ( (_WORD)v4 != 0 )
  {
    v6 = 16 * v4;
    if ( (v6 & 0x8000u) != 0 )
    {
      LOWORD(a2) = a4;
      v7 = -(v6 * (128 - a2));
    }
    else
    {
      LOWORD(a1) = a4;
      v7 = v6 * a1;
    }
    return BYTE1(v7);
  }
  else
  {
    LOBYTE(v5) = 0;
  }
  return v5;
}

