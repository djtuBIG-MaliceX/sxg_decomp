// sub_37237 @ 0x37237 size 0xb1
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_37237@<al>(int a1@<esi>, int a2)
{
  int v2; // ecx
  __int16 v3; // di
  char v4; // dl
  unsigned __int8 v5; // al
  __int16 v6; // ax
  __int16 v7; // di
  int v8; // eax
  char v9; // al
  char result; // al

  v2 = *(_DWORD *)(a1 + 36);
  v3 = 0;
  if ( *(_BYTE *)(a1 + 3) == 0 )
  {
    v4 = *(_BYTE *)(v2 + 80);
    if ( v4 != 0 )
    {
      v5 = *(_BYTE *)(a1 + 4) - 36;
      if ( v5 <= 0x3Du )
      {
        v6 = *(unsigned __int8 *)((char)v5 + v2 + 112);
        if ( v6 != 0 )
          v3 = (__int16)(v6 * v4) / 1024;
      }
    }
  }
  v7 = sub_343F2(*(_DWORD *)(a1 + 36)) + v3;
  if ( v7 > 22 )
    v7 = 22;
  if ( v7 != 0 )
  {
    if ( v7 == 1 )
      v7 = 4;
    else
      v7 = ((__int16)(v7 + 1) >> 1) + 4;
  }
  v8 = *(unsigned __int8 *)(a2 + 11);
  if ( v7 >= v8 )
  {
    v9 = 8 * byte_4F698[v7];
    if ( (unsigned __int16)(8 * (unsigned __int8)byte_4F698[v7]) > 0xE0u )
      v9 = -32;
    *(_BYTE *)(a1 + 103) = v9 & 0xE0;
  }
  else
  {
    v9 = 2 * byte_4F698[v8];
    *(_BYTE *)(a1 + 103) = 0;
  }
  result = v9 & 0xE0;
  byte_F45BA = result;
  return result;
}

