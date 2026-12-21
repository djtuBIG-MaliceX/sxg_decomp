// sub_34A7F @ 0x34a7f size 0x151
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_34A7F@<al>(_BYTE *a1@<esi>)
{
  unsigned __int16 v1; // ax
  int v2; // edi
  int v3; // ebx
  char v4; // al
  char result; // al
  char v6; // bl
  char v7; // al
  char v8; // cl
  char v9; // al
  int v10; // eax
  char v11; // al
  int v12; // eax
  int v13; // [esp+8h] [ebp-Ch]
  char v14; // [esp+Fh] [ebp-5h]
  char v15; // [esp+13h] [ebp-1h]

  HIBYTE(v1) = a1[104];
  LOBYTE(v1) = a1[105];
  v2 = (unsigned __int8)a1[106] | (v1 << 8);
  v3 = sub_31B1C(v2);
  if ( v3 == 0 )
    v13 = sub_30EAA(v2);
  v4 = a1[104];
  if ( v3 == 0 && v13 == 0 )
  {
    v6 = a1[105];
    v15 = a1[104];
    v14 = a1[106];
    switch ( v4 )
    {
      case 0:
        if ( (unsigned __int8)sub_3B101(0, v6, v14) == 0 )
          v6 = a1[256];
        break;
      case '\x7F':
        if ( (unsigned __int8)sub_3B101(127, v6, v14) == 0 )
        {
          v7 = a1[7];
          if ( v7 == 1 )
          {
            v8 = a1[262];
            v9 = a1[261];
          }
          else
          {
            v10 = 7 * (unsigned __int8)(v7 - 2);
            v8 = byte_CF202[v10];
            v9 = byte_CF201[v10];
          }
LABEL_21:
          v6 = v9;
          v14 = v8;
        }
        break;
      case 'y':
        if ( (unsigned __int8)sub_3B101(121, v6, v14) == 0 )
          v6 = a1[258];
        break;
      default:
        if ( v4 == 120 && (unsigned __int8)sub_3B101(120, v6, v14) == 0 )
        {
          v11 = a1[7];
          if ( v11 == 1 )
          {
            v8 = a1[266];
            v9 = a1[265];
          }
          else
          {
            v12 = 7 * (unsigned __int8)(v11 - 2);
            v8 = byte_CF206[v12];
            v9 = byte_CF205[v12];
          }
          goto LABEL_21;
        }
        break;
    }
    a1[1] = v15;
    result = v14;
    a1[2] = v6;
    goto LABEL_23;
  }
  a1[1] = v4;
  a1[2] = a1[105];
  result = a1[106];
LABEL_23:
  a1[3] = result;
  return result;
}

