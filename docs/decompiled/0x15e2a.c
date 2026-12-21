// sub_15E2A @ 0x15e2a size 0x61
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_15E2A@<eax>(int a1@<eax>, int a2@<esi>, _BYTE *a3)
{
  int v3; // edi
  _BYTE *v5; // eax
  char v6; // dl
  char v7; // cl
  char i; // [esp+7h] [ebp-1h]

  v3 = a1;
  if ( a2 == 0 )
    return 5;
  v5 = (_BYTE *)sub_27EF4(a1);
  if ( v5 == nullptr )
    return 1;
  v6 = 0;
  *(_DWORD *)((char *)word_10028 + a2) = v5;
  *(_DWORD *)(a2 + 65580) = v3;
  for ( i = 93; v3 != 0; --v3 )
  {
    v7 = i ^ *a3;
    i = ~i;
    ++a3;
    *v5++ = ((16 * (v6 ^ v7)) | ((unsigned __int8)(v6 ^ v7) >> 4)) ^ 0x5C;
    ++v6;
  }
  return 0;
}

