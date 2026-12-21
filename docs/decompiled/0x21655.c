// sub_21655 @ 0x21655 size 0x9f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __fastcall sub_21655(int a1, int a2, unsigned __int16 a3, unsigned int a4)
{
  char result; // al
  unsigned int v5; // eax
  int v6; // edx
  char v7; // [esp+4h] [ebp-4h]

  result = byte_4CBC0[192 * (unsigned __int8)byte_CB908 + a3];
  v7 = result;
  if ( a3 == 26 || a3 == 40 || a3 == 55 )
  {
    v7 = 3;
  }
  else if ( byte_CB908 == 0
         && a3 >= 0x75u
         && (a3 <= 0x76u || a3 > 0x84u && (a3 <= 0x86u || a3 > 0x94u && (a3 <= 0x96u || a3 == 165))) )
  {
    v5 = sub_21221(a4, a2, 3);
    goto LABEL_16;
  }
  if ( v7 == -1 )
    return result;
  v5 = sub_21221(a4, a2, v7);
LABEL_16:
  a4 = v5;
  sub_21279(a3, v6, (int *)&a4);
  return sub_27A80(a3, a4);
}

