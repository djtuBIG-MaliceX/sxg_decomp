// sub_1093E @ 0x1093e size 0x43
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1093E(int a1, PRKMUTEX Mutex, int a3)
{
  int v3; // esi
  struct _KFLOATING_SAVE FloatSave; // [esp+4h] [ebp-24h] BYREF
  NTSTATUS v6; // [esp+24h] [ebp-4h]

  v6 = KeSaveFloatingPointState(&FloatSave);
  v3 = sub_1201C(a1, Mutex, a3);
  if ( v6 >= 0 )
    KeRestoreFloatingPointState(&FloatSave);
  return v3;
}

