// sub_256F8 @ 0x256f8 size 0x96
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_256F8@<eax>(int a1@<eax>, unsigned int *a2@<edi>, _DWORD *a3@<esi>)
{
  int v4; // edx
  int v5; // edx
  __int16 v6; // ax
  int result; // eax
  __int16 v8; // [esp+4h] [ebp-14h]
  __int16 v9; // [esp+8h] [ebp-10h]
  __int16 v10; // [esp+Ch] [ebp-Ch]
  unsigned int v11; // [esp+10h] [ebp-8h]
  unsigned int v12; // [esp+14h] [ebp-4h]

  v12 = a3[3] & 0xFFFFFFFC;
  v11 = *a3 & 0xFFFFFFFC;
  v10 = sub_256C8(a3[1], v11);
  v9 = sub_256C8(a3[2], v4);
  v8 = sub_256C8(a3[4], v12);
  v6 = sub_256C8(a3[5], v5);
  *a2 = a1 & (a1 - v11 + 1);
  a2[1] = (__int16)a1 & (__int16)(a1 - v10 + 1);
  a2[2] = (__int16)a1 & (__int16)(a1 - v9 + 1);
  a2[3] = a1 & (a1 - v12 + 1);
  result = (__int16)a1 & (__int16)(a1 - v6 + 1);
  a2[4] = (__int16)a1 & (__int16)(a1 - v8 + 1);
  a2[5] = result;
  return result;
}

