// sub_15DC7 @ 0x15dc7 size 0x57
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __stdcall sub_15DC7(int a1)
{
  int v1; // edx
  _BYTE *v2; // edx
  unsigned __int8 v3; // al
  unsigned __int8 v4; // dl
  BOOL result; // eax

  result = false;
  if ( sub_15DA2(a1 + 4) != 0 && sub_15DA2(v1 + 24) != 0 && (v2[44] & 0xEFu) <= 2 && v2[68] <= 0x63u )
  {
    v3 = v2[76];
    if ( v3 != 0 && v3 <= 0xCu )
    {
      v4 = v2[84];
      if ( v4 != 0 && v4 <= 0x1Fu )
        return true;
    }
  }
  return result;
}

