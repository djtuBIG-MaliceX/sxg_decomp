// sub_3C901 @ 0x3c901 size 0xad
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3C901(int a1, _DWORD *a2, int a3)
{
  int v3; // eax
  __int16 v4; // dx
  int v5; // ecx
  int v6; // esi
  _DWORD *v7; // edi
  int i; // ebx
  char *v9; // esi
  __int16 **v10; // esi
  int j; // edi
  unsigned __int8 v13; // [esp+8h] [ebp-4h]

  v3 = sub_39169();
  if ( (__int16)v3 >= (__int16)a3 )
  {
LABEL_6:
    if ( (__int16)a3 > 0 )
    {
      v7 = a2;
      for ( i = (unsigned __int16)a3; i != 0; --i )
      {
        v9 = (char *)&unk_D3A80 + 148 * sub_39138();
        *v7 = v9;
        sub_37B96((int)v9);
        sub_394BA(a1, (int)v9);
        ++v7;
      }
    }
    if ( byte_CF1DF != 0 && (__int16)a3 > 0 )
    {
      v10 = (__int16 **)a2;
      for ( j = (unsigned __int16)a3; j != 0; --j )
        nullsub_6(**v10++);
    }
    return 1;
  }
  else
  {
    v5 = a1;
    LOBYTE(v5) = *(_BYTE *)(a1 + 221);
    v13 = v5;
    v6 = a3;
    do
    {
      v6 -= v3;
      if ( (__int16)v6 <= 0 )
      {
        byte_CF1DF = 1;
        goto LABEL_6;
      }
      LOWORD(v3) = sub_39489(v5, v4, v13);
    }
    while ( (_WORD)v3 != 0 );
    return 0;
  }
}

