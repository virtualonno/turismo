#ifndef GPU_H
#define GPU_H

/* a queued call: the routine, its parameter or a copy of it in buf, and a value */
typedef struct {
	void	(*func)();
	volatile u_long	*param;
	u_long	value;
	u_long	buf[21];
} GpuQueueEntry;

/* the GPU's jump table */
typedef struct {
	char	*ver;
	int	(*addque)();
	int	(*addque2)();
	int	(*clr)();
	int	(*ctl)();
	int	(*cwb)();
	void	(*cwc)();
	int	(*drs)();
	int	(*dws)();
	int	(*exeque)();
	int	(*getctl)();
	int	(*otc)();
	int	(*param)();
	int	(*reset)();
	u_long	(*status)();
	int	(*sync)();
} GpuJumpTable;

#endif
