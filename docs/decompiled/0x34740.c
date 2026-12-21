// sub_34740 @ 0x34740 size 0x7a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_34740@<al>(int a1@<eax>, int a2)
{
  int v3; // eax
  char v4; // bl
  int v5; // edi
  char v6; // dl
  char *v7; // ecx
  int i; // esi
  char v10; // [esp+Eh] [ebp-2h]
  char v11; // [esp+Fh] [ebp-1h]

  v3 = sub_39E97(a2);
  *(_BYTE *)(a1 + 252) = a2;
  v4 = *(_BYTE *)(a1 + 7);
  v5 = v3;
  *(_DWORD *)(a1 + 248) = v3;
  v10 = v4;
  if ( v4 != 1 )
  {
    v6 = *(_BYTE *)(a1 + 1);
    LOBYTE(v3) = *(_BYTE *)(a1 + 2);
    v11 = *(_BYTE *)(a1 + 3);
    v7 = &byte_CF2C8;
    for ( i = 64; i != 0; --i )
    {
      if ( *(v7 - 97) == v4 )
      {
        v7[2] = v11;
        *(v7 - 101) = v11;
        v7[148] = a2;
        v4 = v10;
        *v7 = v6;
        *(v7 - 103) = v6;
        v7[1] = v3;
        *(v7 - 102) = v3;
        *((_DWORD *)v7 + 36) = v5;
      }
      v7 += 288;
    }
  }
  return v3;
}

