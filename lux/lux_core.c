// SPDX-License-Identifier: GPL-2.0
/*
* Generado automáticamente por lux-compiler v5.3.1 (backend kernel-c)
* Origen: lux/sonda_core.lux
* Modo: built-in (obj-y), cero printk/dmesg, cero símbolos exportados (ABI-safe)
*/

#include <linux/atomic.h>
#include <linux/compiler.h>
#include <linux/cred.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/ktime.h>
#include <linux/sched.h>
#include <linux/smp.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/user_namespace.h>
#include <linux/binfmts.h>
#include <trace/events/sched.h>
#ifdef CONFIG_DEBUG_FS
#include <linux/debugfs.h>
#include <linux/seq_file.h>
#endif

static __maybe_unused s64 lux_div_s64(s64 a, s64 b)
{
	if (b == 0 || (a == S64_MIN && b == -1))
		return 0;
	return a / b;
}

static __maybe_unused s64 lux_mod_s64(s64 a, s64 b)
{
	if (b == 0 || (a == S64_MIN && b == -1))
		return 0;
	return a % b;
}

#define LUX_ARR_TOTALES_MAX 4U
static atomic64_t lux_arr_totales[LUX_ARR_TOTALES_MAX];

static __maybe_unused s64 lux_arr_totales_leer(s64 clave)
{
	if (clave < 0 || (u64)clave >= LUX_ARR_TOTALES_MAX)
		return 0;
	return atomic64_read(&lux_arr_totales[(u64)clave]);
}

static __maybe_unused s64 lux_arr_totales_escribir(s64 clave, s64 valor)
{
	if (clave < 0 || (u64)clave >= LUX_ARR_TOTALES_MAX)
		return -1;
	atomic64_set(&lux_arr_totales[(u64)clave], valor);
	return 0;
}

static __maybe_unused s64 lux_arr_totales_inc(s64 clave, s64 delta)
{
	if (clave < 0 || (u64)clave >= LUX_ARR_TOTALES_MAX)
		return 0;
	return atomic64_add_return(delta, &lux_arr_totales[(u64)clave]);
}

#define LUX_HASH_POR_UID_MAX 256U
struct lux_hash_por_uid_entrada {
	u8 estado; /* 0=vacio, 1=ocupado, 2=borrado */
	s64 clave;
	s64 valor;
};
static struct lux_hash_por_uid_entrada lux_hash_por_uid[LUX_HASH_POR_UID_MAX];
static DEFINE_RAW_SPINLOCK(lux_hash_por_uid_lock);

static __maybe_unused u32 lux_hash_por_uid_idx(s64 clave)
{
	u64 h = (u64)clave * 11400714819323198485ULL;
	h ^= h >> 33;
	return (u32)(h % LUX_HASH_POR_UID_MAX);
}

static __maybe_unused s64 lux_hash_por_uid_leer(s64 clave)
{
	unsigned long flags;
	u32 base = lux_hash_por_uid_idx(clave);
	u32 i;
	s64 res = 0;

	raw_spin_lock_irqsave(&lux_hash_por_uid_lock, flags);
	for (i = 0; i < LUX_HASH_POR_UID_MAX; i++) {
		u32 pos = (base + i) % LUX_HASH_POR_UID_MAX;
		u8 st = lux_hash_por_uid[pos].estado;
		if (st == 0)
			break;
		if (st == 1 && lux_hash_por_uid[pos].clave == clave) {
			res = lux_hash_por_uid[pos].valor;
			break;
		}
	}
	raw_spin_unlock_irqrestore(&lux_hash_por_uid_lock, flags);
	return res;
}

static __maybe_unused s64 lux_hash_por_uid_escribir(s64 clave, s64 valor)
{
	unsigned long flags;
	u32 base = lux_hash_por_uid_idx(clave);
	u32 i;
	s64 hueco = -1;
	s64 res = -1;

	raw_spin_lock_irqsave(&lux_hash_por_uid_lock, flags);
	for (i = 0; i < LUX_HASH_POR_UID_MAX; i++) {
		u32 pos = (base + i) % LUX_HASH_POR_UID_MAX;
		u8 st = lux_hash_por_uid[pos].estado;
		if (st == 1 && lux_hash_por_uid[pos].clave == clave) {
			lux_hash_por_uid[pos].valor = valor;
			res = 0;
			goto salir;
		}
		if (st == 2 && hueco < 0)
			hueco = (s64)pos;
		if (st == 0) {
			u32 dst = (hueco >= 0) ? (u32)hueco : pos;
			lux_hash_por_uid[dst].estado = 1;
			lux_hash_por_uid[dst].clave = clave;
			lux_hash_por_uid[dst].valor = valor;
			res = 0;
			goto salir;
		}
	}
	if (hueco >= 0) {
		lux_hash_por_uid[(u32)hueco].estado = 1;
		lux_hash_por_uid[(u32)hueco].clave = clave;
		lux_hash_por_uid[(u32)hueco].valor = valor;
		res = 0;
	}
salir:
	raw_spin_unlock_irqrestore(&lux_hash_por_uid_lock, flags);
	return res;
}

static __maybe_unused s64 lux_hash_por_uid_inc(s64 clave, s64 delta)
{
	unsigned long flags;
	u32 base = lux_hash_por_uid_idx(clave);
	u32 i;
	s64 hueco = -1;
	s64 res = 0;

	raw_spin_lock_irqsave(&lux_hash_por_uid_lock, flags);
	for (i = 0; i < LUX_HASH_POR_UID_MAX; i++) {
		u32 pos = (base + i) % LUX_HASH_POR_UID_MAX;
		u8 st = lux_hash_por_uid[pos].estado;
		if (st == 1 && lux_hash_por_uid[pos].clave == clave) {
			lux_hash_por_uid[pos].valor = (s64)((u64)lux_hash_por_uid[pos].valor + (u64)delta);
			res = lux_hash_por_uid[pos].valor;
			goto salir;
		}
		if (st == 2 && hueco < 0)
			hueco = (s64)pos;
		if (st == 0) {
			u32 dst = (hueco >= 0) ? (u32)hueco : pos;
			lux_hash_por_uid[dst].estado = 1;
			lux_hash_por_uid[dst].clave = clave;
			lux_hash_por_uid[dst].valor = delta;
			res = delta;
			goto salir;
		}
	}
	if (hueco >= 0) {
		lux_hash_por_uid[(u32)hueco].estado = 1;
		lux_hash_por_uid[(u32)hueco].clave = clave;
		lux_hash_por_uid[(u32)hueco].valor = delta;
		res = delta;
	}
salir:
	raw_spin_unlock_irqrestore(&lux_hash_por_uid_lock, flags);
	return res;
}

static __maybe_unused s64 lux_hash_por_uid_borrar(s64 clave)
{
	unsigned long flags;
	u32 base = lux_hash_por_uid_idx(clave);
	u32 i;
	s64 res = -1;

	raw_spin_lock_irqsave(&lux_hash_por_uid_lock, flags);
	for (i = 0; i < LUX_HASH_POR_UID_MAX; i++) {
		u32 pos = (base + i) % LUX_HASH_POR_UID_MAX;
		u8 st = lux_hash_por_uid[pos].estado;
		if (st == 0)
			break;
		if (st == 1 && lux_hash_por_uid[pos].clave == clave) {
			lux_hash_por_uid[pos].estado = 2;
			res = 0;
			break;
		}
	}
	raw_spin_unlock_irqrestore(&lux_hash_por_uid_lock, flags);
	return res;
}

static atomic64_t lux_core_eventos;

static s64 lux_prog_exec(s64 lux_ctx)
{
	s64 lux_v_0_uid __maybe_unused = 0;
	(void)lux_ctx;
	atomic64_inc(&lux_core_eventos);
	lux_v_0_uid = (s64)from_kuid_munged(&init_user_ns, current_uid());
	(void)(lux_arr_totales_inc((s64)(0LL), (s64)1LL));
	if ((s64)((lux_v_0_uid) == ((s64)(0LL)))) {
		(void)(lux_arr_totales_inc((s64)(1LL), (s64)1LL));
	}
	(void)(lux_hash_por_uid_inc(lux_v_0_uid, (s64)1LL));
	return 0;
}

static void lux_tp_sched_process_exec(void *data,
				      struct task_struct *p,
				      pid_t old_pid,
				      struct linux_binprm *bprm)
{
	(void)data;
	(void)p;
	(void)old_pid;
	(void)bprm;
	(void)lux_prog_exec(0);
}

#ifdef CONFIG_DEBUG_FS
static int lux_core_show(struct seq_file *m, void *v)
{
	(void)v;
	seq_printf(m, "lux_core=activo enganche=tracepoint:sched/sched_process_exec eventos=%lld\n",
		   (long long)atomic64_read(&lux_core_eventos));
	{
		u32 i;
		seq_puts(m, "[totales]\n");
		for (i = 0; i < LUX_ARR_TOTALES_MAX; i++) {
			s64 val = atomic64_read(&lux_arr_totales[i]);
			if (val != 0)
				seq_printf(m, "%u=%lld\n", i, (long long)val);
		}
	}
	{
		u32 i;
		seq_puts(m, "[por_uid]\n");
		for (i = 0; i < LUX_HASH_POR_UID_MAX; i++) {
			unsigned long flags;
			bool ok = false;
			s64 k = 0, val = 0;
			raw_spin_lock_irqsave(&lux_hash_por_uid_lock, flags);
			if (lux_hash_por_uid[i].estado == 1) {
				ok = true;
				k = lux_hash_por_uid[i].clave;
				val = lux_hash_por_uid[i].valor;
			}
			raw_spin_unlock_irqrestore(&lux_hash_por_uid_lock, flags);
			if (ok)
				seq_printf(m, "%lld=%lld\n", (long long)k, (long long)val);
		}
	}
	return 0;
}
DEFINE_SHOW_ATTRIBUTE(lux_core);
#endif

static int __init lux_core_init(void)
{
	int ret;

	ret = register_trace_sched_process_exec(lux_tp_sched_process_exec, NULL);
	if (ret)
		return ret;

#ifdef CONFIG_DEBUG_FS
	debugfs_create_file("lux_core", 0400, NULL, NULL, &lux_core_fops);
#endif
	return 0;
}
late_initcall(lux_core_init);
