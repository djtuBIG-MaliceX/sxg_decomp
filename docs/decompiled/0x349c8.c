// sub_349C8 @ 0x349c8 size 0xb7
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_349C8@<al>(_BYTE *a1@<esi>)
{
  unsigned __int16 v1; // bx
  int v2; // ebx
  int v3; // edi
  char result; // al
  char v5; // dl
  char v6; // al
  char v7; // bl
  int v8; // [esp+Ch] [ebp-8h]
  char v9; // [esp+13h] [ebp-1h]

  HIBYTE(v1) = a1[104];
  LOBYTE(v1) = a1[105];
  v2 = (unsigned __int8)a1[106] | (v1 << 8);
  v3 = sub_31B1C(v2);
  if ( v3 == 0 )
    v8 = sub_30EAA(v2);
  if ( v3 != 0 || v8 != 0 )
  {
    a1[1] = a1[104];
    a1[2] = a1[105];
    result = a1[106];
  }
  else
  {
    v5 = a1[106];
    v6 = a1[7];
    v7 = a1[104];
    a1[105] = 0;
    LOBYTE(v8) = v5;
    v9 = v6;
    if ( v6 != 0 )
    {
      v7 = 0;
      if ( (unsigned __int8)sub_3B0DC(0, 0, v5) == 0 )
        LOBYTE(v8) = byte_CF202[7 * (unsigned __int8)(v9 - 2)];
    }
    else if ( (unsigned __int8)sub_3B0BE(v7, 0, v8) == 0 )
    {
      v7 = a1[255];
    }
    a1[2] = 0;
    result = v8;
    a1[1] = v7;
  }
  a1[3] = result;
  return result;
}

