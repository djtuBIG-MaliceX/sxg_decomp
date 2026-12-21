// sub_352F6 @ 0x352f6 size 0x84
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_352F6@<eax>(int a1@<eax>, _BYTE *a2@<edx>)
{
  unsigned __int8 *v2; // eax
  int v3; // ecx
  int result; // eax
  int v5; // ecx

  v2 = *(unsigned __int8 **)(a1 + 36);
  dword_F45D4 = v2[8] + ((v2[7] + (v2[6] << 8)) << 8);
  byte_F45CB = v2[12];
  dword_F45D0 = v2[11] + ((v2[10] + (v2[9] << 8)) << 8);
  v3 = v2[5] + ((v2[4] + (v2[3] << 8)) << 8);
  if ( *a2 == 0xFF )
    LOWORD(result) = 0;
  else
    LOWORD(result) = (unsigned __int8)a2[76] + ((unsigned __int8)a2[75] << 7);
  result = (unsigned __int16)result;
  v5 = v3 - (unsigned __int16)result;
  if ( v5 < 0 )
    v5 = 0;
  dword_F45CC = v5;
  return result;
}

