// sub_36F41 @ 0x36f41 size 0x22f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_36F41(int a1)
{
  int v1; // ecx
  _BYTE *v2; // esi
  int v3; // eax
  unsigned __int16 v4; // bx
  unsigned __int16 v5; // di
  unsigned __int16 v6; // bp
  char v7; // al
  unsigned __int8 *v8; // eax
  __int16 v9; // cx
  unsigned __int16 v10; // ax
  __int16 result; // ax
  unsigned __int16 v12; // [esp+10h] [ebp-4h]

  v1 = a1;
  v2 = *(_BYTE **)(a1 + 36);
  if ( byte_CF1C3 != 0 )
  {
    v4 = (unsigned __int8)v2[17];
    v5 = (unsigned __int8)v2[19];
    v6 = (unsigned __int8)v2[18];
    v12 = (unsigned __int8)v2[20];
    if ( byte_F455D == 1 )
    {
      sub_383FC(65);
      sub_383FC(66);
      sub_383FC(64);
      byte_F455D = 0;
      v1 = a1;
    }
  }
  else if ( v2[220] == byte_CF1C4 )
  {
    if ( *(_BYTE *)(a1 + 3) == 0
      || (byte_CF1E0 != 1 || v2[7] != 1 ? (v3 = *(_DWORD *)(a1 + 48)) : (v3 = *(_DWORD *)(a1 + 52)),
          *(_BYTE *)(v3 + 7) != 0) )
    {
      v5 = 0;
      v4 = 0;
      v6 = 0;
      v12 = 127;
    }
    else
    {
      v4 = (unsigned __int8)v2[17];
      v5 = (unsigned __int8)v2[19];
      v6 = (unsigned __int8)v2[18];
      v12 = 0;
    }
    if ( byte_F4901 != v2[19] )
    {
      byte_F4901 = v2[19];
      sub_3878F(v2[11], v2[108]);
      v1 = a1;
    }
    if ( byte_F4902 != v2[18] )
    {
      byte_F4902 = v2[18];
      sub_3878F(v2[11], v2[108]);
      v1 = a1;
    }
    v7 = v2[14];
    if ( v7 == 0 )
      v7 = 64;
    if ( byte_F4903 != v7 )
    {
      byte_F4903 = v7;
      sub_3878F(v2[11], v2[108]);
      v1 = a1;
    }
    byte_F455D = 1;
  }
  else
  {
    v5 = (unsigned __int8)v2[19];
    v6 = (unsigned __int8)v2[18];
    v12 = 0;
    v4 = 127;
  }
  if ( *(_BYTE *)(v1 + 3) != 0 )
  {
    v8 = byte_CF1E0 == 1 && v2[7] == 1 ? *(unsigned __int8 **)(v1 + 52) : *(unsigned __int8 **)(v1 + 48);
    v5 = (unsigned __int16)(v5 * v8[5]) >> 7;
    v6 = (unsigned __int16)(v6 * v8[6]) >> 7;
    if ( byte_CF1C3 != 0 || v2[220] != byte_CF1C4 )
      v12 = (unsigned __int16)(v12 * v8[7]) >> 7;
  }
  byte_F45BD = byte_4FA60[v4];
  v9 = (unsigned __int8)byte_4F498[*(unsigned __int8 *)(v1 + 123)];
  byte_F45BC = byte_4F418[v5];
  v10 = (unsigned __int8)byte_4F418[v6];
  if ( byte_F4543 == 0 )
  {
    v10 += v9;
    if ( v10 > 0xFFu )
      LOBYTE(v10) = -1;
  }
  byte_F45BE = v10;
  result = (unsigned __int8)byte_4F418[v12];
  if ( byte_CF1C3 == 1 && byte_F4542 == 0 )
  {
    result += v9;
    if ( (unsigned __int16)result > 0xFFu )
      result = 255;
  }
  byte_F45BF = result;
  return result;
}

