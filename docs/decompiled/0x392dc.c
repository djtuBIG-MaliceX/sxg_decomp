// sub_392DC @ 0x392dc size 0x64
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __fastcall sub_392DC(int a1, int a2)
{
  _BYTE *v2; // esi
  __int16 v3; // bx
  _BYTE *v4; // eax
  int i; // ecx
  __int16 j; // di
  __int16 v7; // ax
  __int16 v9; // [esp+10h] [ebp-4h]

  v9 = -1;
  v2 = &unk_D3B0E;
  v3 = 256;
  v4 = &unk_D3B0E;
  for ( i = 512; i != 0; --i )
  {
    *v4 = 0;
    v4 += 148;
  }
  for ( j = 0; j < 512; ++j )
  {
    if ( *(v2 - 135) != 0 && *v2 == 0 )
    {
      v7 = sub_39230(i, a2, v2 - 142);
      if ( v7 < v3 )
      {
        v3 = v7;
        v9 = j;
      }
    }
    v2 += 148;
  }
  return v9;
}

