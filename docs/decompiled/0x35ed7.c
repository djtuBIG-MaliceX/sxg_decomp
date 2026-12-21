// sub_35ED7 @ 0x35ed7 size 0x3b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_35ED7@<al>(int a1@<eax>, int a2@<edx>, int a3@<ecx>, unsigned __int8 a4)
{
  int v4; // ecx
  int v6; // ecx
  int v7; // eax

  LOWORD(a3) = *(unsigned __int8 *)(a1 + 43);
  v4 = a3 - 64;
  if ( (_WORD)v4 == 0 )
    return 0;
  v6 = 16 * v4;
  if ( (v6 & 0x8000u) != 0 )
  {
    LOWORD(a2) = a4;
    v7 = -(v6 * (128 - a2));
  }
  else
  {
    LOWORD(v7) = v6 * a4;
  }
  return BYTE1(v7);
}

