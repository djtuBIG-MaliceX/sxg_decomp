// sub_18F67 @ 0x18f67 size 0xeb
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__userpurge sub_18F67@<eax>(int a1@<eax>, _DWORD *a2)
{
  int v2; // edi
  int v4; // ebx
  unsigned int v5; // eax
  int i; // ecx

  v2 = dword_CB8E8;
  if ( dword_CB8E8 == 4 )
  {
    sub_18E2D(a1);
    v2 = dword_CB8E8;
  }
  if ( v2 == 0 )
  {
    sub_18E13(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 32, a1);
    v4 = (a1 + 127) >> 7;
    sub_18E13(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 8224, v4);
    sub_18E13(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 8288, v4);
    sub_18E13(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 8352, v4);
    sub_18E13(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 8416, v4);
    sub_18E13(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 8480, v4);
    sub_18E13(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 8544, v4);
    sub_18E13(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 8608, v4);
    sub_18E13(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 8672, v4);
    v5 = ((unsigned int)dword_C9638 & 0xFFFFFFE0) + 8736;
    for ( i = 7; i != 0; --i )
    {
      *(_DWORD *)(v5 + 8 * i - 8) = 0;
      *(_DWORD *)(v5 + 8 * i - 4) = 0;
    }
  }
  *a2 = ((unsigned int)dword_C9638 & 0xFFFFFFE0) + 32 + 2 * v2;
  a2[1] = (int)a2[3] >> 7;
  dword_CB8EC[v2] = (int)a2;
  dword_CB8E8 = v2 + 1;
  return a2;
}

