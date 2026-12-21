// sub_330B4 @ 0x330b4 size 0x9f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 *sub_330B4()
{
  unsigned __int8 v0; // bl
  int v1; // eax
  int v2; // eax
  int v3; // eax
  __int16 *result; // eax
  unsigned __int8 v5; // cl
  int i; // esi
  unsigned __int8 v7; // cl
  char v8; // dl
  int v9; // ebx
  _BYTE *v10; // ecx
  int j; // esi
  char v12; // dl
  __int16 *v13; // [esp+8h] [ebp-4h]

  v0 = sub_380C3(2);
  v1 = (unsigned __int8)((unsigned __int16)sub_380C3(2) >> 8);
  if ( v1 != 0 )
  {
    v2 = v1 - 1;
    if ( v2 != 0 )
    {
      v3 = v2 - 1;
      if ( v3 != 0 )
      {
        if ( v3 == 1 )
          result = &word_549F8[16 * v0];
        else
          result = v13;
      }
      else
      {
        result = &word_548D8[16 * v0];
      }
    }
    else
    {
      result = &word_54878[16 * v0];
    }
  }
  else
  {
    result = &word_54598[16 * v0];
  }
  v5 = 43;
  for ( i = 10; i != 0; --i )
  {
    byte_CF180[v5] = (unsigned __int16)*result >> 7;
    v7 = v5 + 1;
    v8 = *(_BYTE *)result & 0x7F;
    v9 = v7;
    v5 = v7 + 1;
    ++result;
    byte_CF180[v9] = v8;
  }
  v10 = &unk_CF1CA;
  for ( j = 6; j != 0; --j )
  {
    v12 = *(_BYTE *)result++;
    *v10++ = v12;
  }
  return result;
}

