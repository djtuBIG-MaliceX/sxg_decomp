// sub_3BF26 @ 0x3bf26 size 0x5e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_3BF26@<eax>(int a1@<eax>, int a2, int a3, int a4, __int16 a5)
{
  int v5; // edx
  int v6; // eax
  int v7; // esi
  int v8; // eax
  int result; // eax

  HIWORD(v5) = HIWORD(a2);
  LOWORD(a1) = *(unsigned __int8 *)(a2 + 8);
  HIWORD(v7) = HIWORD(a3);
  LOWORD(v7) = *(unsigned __int8 *)(a3 + 13);
  v6 = v7 + a1;
  LOWORD(v7) = *(char *)(a4 + 6);
  v8 = v6 + v7 - 128;
  if ( a5 == 0 )
  {
    LOWORD(v7) = (unsigned __int8)byte_CF1DE;
    v8 = v8 + v7 - 64;
  }
  LOWORD(v5) = *(char *)(a2 + 183);
  result = v5 + v8;
  if ( (result & 0x8000u) == 0 )
  {
    if ( (__int16)result <= 127 )
      *(_BYTE *)(a4 + 6) = result;
    else
      *(_BYTE *)(a4 + 6) = 127;
  }
  else
  {
    *(_BYTE *)(a4 + 6) = 0;
  }
  return result;
}

