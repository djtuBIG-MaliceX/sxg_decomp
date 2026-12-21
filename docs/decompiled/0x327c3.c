// sub_327C3 @ 0x327c3 size 0xe4
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __usercall sub_327C3@<al>(__int16 *a1@<esi>)
{
  int v1; // edi
  char v2; // al
  char v3; // cl
  unsigned __int8 result; // al
  __int16 v5; // dx
  bool v6; // zf
  unsigned __int8 v7; // cl

  v1 = (unsigned __int16)*a1;
  v2 = sub_357C5(*a1);
  v3 = v2 & 0xC0;
  result = ~(4 * v2) & 0xFC;
  if ( v3 < 0 )
  {
    v5 = 2 * *((unsigned __int8 *)a1 + 118);
    if ( (unsigned __int16)v5 > 0xC0u )
      v5 = 192;
    if ( result >= (unsigned __int16)v5 )
      result -= v5;
    else
      result = 0;
    *((_BYTE *)a1 + 114) = result;
  }
  switch ( *((_BYTE *)a1 + 2) )
  {
    case 1:
      if ( *((_BYTE *)a1 + 3) != 1 || *((_BYTE *)a1 + 141) != 0 )
        v7 = v3 != -64 ? 32 : 0x80;
      else
        v7 = 112;
      goto LABEL_23;
    case 3:
      goto LABEL_13;
    case 4:
      if ( *((_BYTE *)a1 + 3) != 1 || *((_BYTE *)a1 + 141) != 0 )
        v7 = 32;
      else
        v7 = *((_BYTE *)a1 + 144) == 0 ? 0x80 : 112;
LABEL_23:
      if ( v7 <= result )
        return result;
      v6 = *((_BYTE *)a1 + 113) == 0;
      goto LABEL_25;
    default:
      break;
  }
  if ( *((_BYTE *)a1 + 2) != 5 )
  {
    v6 = *((_BYTE *)a1 + 2) == 6;
LABEL_25:
    if ( v6 )
    {
      *((_BYTE *)a1 + 2) = 0;
      *((_BYTE *)a1 + 144) = 0;
      *((_BYTE *)a1 + 114) = 0;
      *((_BYTE *)a1 + 124) &= ~1u;
      return sub_36B8B(a1);
    }
    return result;
  }
LABEL_13:
  if ( v3 == -64 )
  {
    result = sub_35758(v1, *((unsigned __int8 *)a1 + 111), *((unsigned __int8 *)a1 + 112));
    *((_BYTE *)a1 + 2) = 4;
  }
  return result;
}

