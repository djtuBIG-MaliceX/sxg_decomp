// sub_380C3 @ 0x380c3 size 0x12d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_380C3(int a1)
{
  unsigned __int8 v1; // dl
  unsigned __int8 v2; // cl
  unsigned __int8 v3; // cl
  int v4; // eax
  int v5; // eax
  int v6; // eax
  unsigned __int8 v7; // cl

  v1 = 0;
  if ( (_BYTE)a1 == 0 )
  {
    if ( byte_CF180[0] <= 0x13u && byte_CF180[0] != 18 )
    {
      if ( byte_CF180[0] >= 0x10u )
      {
        v3 = byte_4FCD4[10 * (unsigned __int8)(byte_CF180[0] - 16) + (unsigned __int8)byte_CF181];
        return v3 + (v1 << 8);
      }
      if ( byte_CF180[0] <= 4u )
      {
        v3 = byte_4FCA0[10 * (unsigned __int8)byte_CF180[0] + (unsigned __int8)byte_CF181];
        return v3 + (v1 << 8);
      }
    }
    goto LABEL_19;
  }
  if ( (unsigned __int8)a1 == 1 )
  {
    v7 = byte_CF195;
    if ( (unsigned __int8)byte_CF195 >= 0xAu )
      v7 = 0;
    if ( (unsigned __int8)byte_CF194 <= 0x43u && (unsigned __int8)byte_CF194 >= 0x41u )
    {
      v3 = byte_4FCFC[10 * (unsigned __int8)(byte_CF194 - 65) + v7];
      return v3 + (v1 << 8);
    }
    goto LABEL_19;
  }
  if ( (unsigned __int8)a1 != 2 )
  {
    v1 = HIBYTE(a1);
    v3 = HIBYTE(a1);
    return v3 + (v1 << 8);
  }
  v2 = byte_CF1AA;
  if ( (unsigned __int8)byte_CF1AA >= 0xAu )
    v2 = 0;
  if ( (unsigned __int8)byte_CF1A9 > 0x4Eu )
  {
    v3 = 1;
    return v3 + (v1 << 8);
  }
  if ( (unsigned __int8)byte_CF1A9 >= 0x40u )
  {
    v4 = v2 + 10 * (unsigned __int8)(byte_CF1A9 - 64);
    v3 = byte_4FDA8[v4];
    v1 = byte_4FEC8[v4];
    return v3 + (v1 << 8);
  }
  if ( byte_CF1A9 == 20 )
  {
    v5 = v2;
    v3 = byte_4FD98[v2];
    v1 = byte_4FEB8[v5];
    return v3 + (v1 << 8);
  }
  if ( (unsigned __int8)byte_CF1A9 <= 0xBu )
  {
    v6 = v2 + 10 * (unsigned __int8)byte_CF1A9;
    v3 = byte_4FD20[v6];
    v1 = byte_4FE40[v6];
    return v3 + (v1 << 8);
  }
  v3 = 1;
  if ( byte_CF1C3 == 1 )
LABEL_19:
    v3 = 0;
  return v3 + (v1 << 8);
}

