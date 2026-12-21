// sub_35F74 @ 0x35f74 size 0x75
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned int __userpurge sub_35F74@<eax>(int a1@<ecx>, int a2@<ebx>, unsigned __int8 a3)
{
  __int16 v3; // si
  unsigned __int8 *v4; // edx
  int v5; // ecx
  unsigned int v6; // eax
  unsigned int result; // eax

  v3 = a3;
  v4 = (unsigned __int8 *)&unk_4F198;
  if ( *(char *)(a1 + 5) < 0 )
    v4 = (unsigned __int8 *)&unk_4F218;
  LOWORD(a1) = *(unsigned __int8 *)(a1 + 42);
  v5 = a1 - 64;
  if ( *(_BYTE *)(*(_DWORD *)(a2 + 36) + 192) != 0 )
  {
    if ( (v5 & 0x8000u) == 0 )
    {
      v3 = a3 - 32;
      if ( v3 <= 0 )
        v3 = 1;
      goto LABEL_8;
    }
LABEL_9:
    v6 = -36 * v5 * v4[a3];
    goto LABEL_10;
  }
  if ( (v5 & 0x8000u) != 0 )
    goto LABEL_9;
LABEL_8:
  LOWORD(v4) = v4[v3];
  v6 = 36 * v5 * (128 - (_DWORD)v4);
LABEL_10:
  result = v6 >> 7;
  *(_BYTE *)(a2 + 90) = result;
  return result;
}

