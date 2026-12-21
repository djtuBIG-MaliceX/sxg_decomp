// sub_3630C @ 0x3630c size 0x87
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __userpurge sub_3630C@<ax>(int a1@<eax>, int a2@<ecx>, unsigned __int8 a3, int a4)
{
  __int16 v4; // ax
  int v5; // ecx
  int v6; // eax
  int v7; // eax
  int v8; // ecx
  int v10; // [esp+Ch] [ebp+Ch]
  int v11; // [esp+Ch] [ebp+Ch]

  if ( (a4 & 0x8000u) != 0 )
  {
    LOWORD(a1) = a3;
    v5 = *(unsigned __int8 *)(a2 + 17);
    v6 = -(a4 * a1);
    LOWORD(v6) = BYTE1(v6);
    v7 = -75 * (a4 + v6);
    v11 = v7;
    if ( v5 != 0 )
    {
      v8 = v5 - 1;
      if ( v8 != 0 )
      {
        if ( v8 == 2 )
          v7 *= 2;
        return -v7;
      }
    }
    else
    {
      LOWORD(v11) = (__int16)v7 >> 1;
    }
    LOWORD(v11) = (__int16)v11 >> 1;
    v7 = v11;
    return -v7;
  }
  v4 = a4;
  if ( (_WORD)a4 != 0 )
    v4 = a4 + 1;
  LOWORD(v10) = 75 * (v4 - (unsigned __int8)((unsigned __int16)(v4 * a3) >> 8));
  if ( *(_BYTE *)(a2 + 17) == 0 )
  {
    LOWORD(v10) = (__int16)v10 >> 1;
  }
  else if ( *(_BYTE *)(a2 + 17) != 1 )
  {
    if ( *(_BYTE *)(a2 + 17) == 3 )
      LOWORD(v10) = 150 * (v4 - (unsigned __int8)((unsigned __int16)(v4 * a3) >> 8));
    return v10;
  }
  LOWORD(v10) = (__int16)v10 >> 1;
  return v10;
}

