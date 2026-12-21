// sub_37F66 @ 0x37f66 size 0x15d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_37F66(char a1)
{
  char result; // al
  unsigned __int8 v2; // cl
  int v3; // eax
  char v4; // cl
  int v5; // eax
  int v6; // eax
  unsigned __int8 v7; // cl
  unsigned __int8 v8; // cl

  if ( a1 == 0 )
  {
    v8 = byte_CF181;
    result = byte_CF180[0];
    if ( (unsigned __int8)byte_CF181 >= 0xAu )
      v8 = 0;
    if ( byte_CF180[0] <= 0x13u && byte_CF180[0] != 18 )
    {
      if ( byte_CF180[0] >= 0x10u )
      {
        result = byte_4FCD4[10 * (unsigned __int8)(byte_CF180[0] - 16) + v8];
LABEL_31:
        byte_F4679 = result;
        return result;
      }
      if ( byte_CF180[0] <= 4u )
      {
        result = byte_4FCA0[10 * (unsigned __int8)byte_CF180[0] + v8];
        goto LABEL_31;
      }
    }
    byte_F4679 = 0;
    return result;
  }
  if ( a1 == 1 )
  {
    v7 = byte_CF195;
    result = byte_CF194;
    if ( (unsigned __int8)byte_CF195 >= 0xAu )
      v7 = 0;
    if ( (unsigned __int8)byte_CF194 > 0x43u || (unsigned __int8)byte_CF194 < 0x41u )
    {
      byte_F467A = 0;
    }
    else
    {
      result = byte_4FCFC[10 * (unsigned __int8)(byte_CF194 - 65) + v7];
      byte_F467A = result;
    }
  }
  else
  {
    result = a1 - 2;
    if ( a1 != 2 )
      return result;
    v2 = byte_CF1AA;
    result = byte_CF1A9;
    if ( (unsigned __int8)byte_CF1AA >= 0xAu )
      v2 = 0;
    if ( (unsigned __int8)byte_CF1A9 > 0x4Eu )
    {
      byte_F467B = 1;
      byte_F4678 = 0;
      return result;
    }
    if ( (unsigned __int8)byte_CF1A9 >= 0x40u )
    {
      v3 = v2 + 10 * (unsigned __int8)(byte_CF1A9 - 64);
      v4 = byte_4FDA8[v3];
      result = byte_4FEC8[v3];
LABEL_12:
      byte_F467B = v4;
      byte_F4678 = result;
      return result;
    }
    if ( byte_CF1A9 == 20 )
    {
      v5 = v2;
      v4 = byte_4FD98[v2];
      result = byte_4FEB8[v5];
      goto LABEL_12;
    }
    if ( (unsigned __int8)byte_CF1A9 <= 0xBu )
    {
      v6 = v2 + 10 * (unsigned __int8)byte_CF1A9;
      v4 = byte_4FD20[v6];
      result = byte_4FE40[v6];
      goto LABEL_12;
    }
    byte_F4678 = 0;
    byte_F467B = byte_CF1C3 != 1;
  }
  return result;
}

