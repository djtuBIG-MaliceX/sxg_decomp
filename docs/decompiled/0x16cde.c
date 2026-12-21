// sub_16CDE @ 0x16cde size 0x82
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_16CDE@<eax>(int a1@<eax>, _DWORD *a2@<edi>)
{
  unsigned int v2; // ebx
  int v3; // ecx
  int v4; // esi
  int v5; // ecx
  int v6; // eax
  char v7; // cl
  int v9; // [esp+8h] [ebp-4h]

  v2 = *(int *)((char *)&dword_6E0C8 + a1);
  v3 = a2[85];
  v4 = (v3 >> 9) & 7;
  v5 = (v3 >> 12) & 0xF;
  v9 = 705600 * (a2[85] & 0xFFFu) / v2;
  v6 = (int)(v4 * (705600 * (unsigned int)(unsigned __int8)a2[86] / v2)) >> 2;
  if ( v5 != 0 )
  {
    if ( v5 >= 8 )
    {
      v7 = 16 - v5;
      v9 >>= v7;
      v6 >>= v7;
    }
    else
    {
      v9 <<= v5;
      v6 <<= v5;
    }
  }
  a2[89] = v6;
  a2[15] = v9;
  return sub_167E8((int)a2);
}

