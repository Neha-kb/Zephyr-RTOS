/*--------------------------------------------------------------------
	 Group Members:  Gopalapillai, Balagopal; Kattalaparambi Binesh, Neha; Vaitheeswaran, Kirthika; Verma, Riya
	 If TDA fails and the task is not schedulable, -1 will be displayed.
	 ---------------------------------------------------------------------*/
#include <math.h>
#include <stdio.h>
#include "acceptance_test.h"

void utilization_bound_test(struct task_params **params, unsigned int task_id,
			    AcceptanceTestResult results[])
{
	double utilization = 0;
	bool accepted = false;
	unsigned int n = 0;
	/*--------------------------------------------------------------------
	 * TODO 1: Implement the Utilization Bound Test from the lecture
	 ---------------------------------------------------------------------*/
	for (unsigned int i = 0; i <= task_id; i++) {
		if (i == task_id || results[i].accepted) {
			utilization += (double)params[i]->execution_time_ms /
			               (double)params[i]->period_ms;
			n++; //consider exactly those higher-priority tasks that were  previously accepted. 
		}
	}

	double bound = n * (pow(2.0, 1.0 / n) - 1.0);

	accepted = (utilization <= bound);
	results[task_id].accepted = accepted;
	results[task_id].info.util = utilization;

	printf("Utiliization Test (Task %d): %f (%s)\n", task_id + 1, utilization,
	       accepted ? "accepted" : "rejected");
}

void worst_case_simulation(struct task_params **params, unsigned int task_id,
			   AcceptanceTestResult results[])
{
	int32_t completion_time = 0;
	bool accepted = false;

	/*--------------------------------------------------------------------
	 * TODO 2: Implement the Worst Case Simulation from the lecture
	 ---------------------------------------------------------------------*/
	// ___________________________ END _____________________________________
	struct task_params *ti = params[task_id];
	int32_t Ci = ti->execution_time_ms;
	int32_t pi = ti->period_ms;
	int32_t di = pi;

	completion_time = Ci;

	for (unsigned int k = 0; k < task_id; k++) {
		if (!results[k].accepted) //consider exactly those higher-priority tasks that were  previously accepted.
			continue;

		struct task_params *tk = params[k];
		int32_t ek = tk->execution_time_ms;
		int32_t pk = tk->period_ms;

		int32_t njobs = (pi + pk - 1) / pk; // ceil(Pi / Pk)

		completion_time += njobs * ek;
	}

	accepted = (completion_time <= di);
	results[task_id].accepted = accepted;
	results[task_id].info.wcs_result = completion_time;

	printf("Worst Case Simulation (Task %d): %d ms (%s)\n", task_id + 1, completion_time,
	       accepted ? "accepted" : "rejected");
}

void time_demand_analysis(struct task_params **params, unsigned int task_id,
			  AcceptanceTestResult results[])
{
	int32_t t_next = 0;
	bool accepted = false;

	/*--------------------------------------------------------------------
	 * TODO 3: Implement the Time Demand Analysis from the lecture
	 ---------------------------------------------------------------------*/
	int32_t ei = params[task_id]->execution_time_ms; // execution time of task k
    int32_t di = params[task_id]->period_ms;         // deadline = period

    /* Try all time points t from ei to di */
    for (int32_t t = ei; t <= di; t++) {

        int32_t demand = ei;

        /* wait time due to already-accepted higher priority tasks */
        for (unsigned int j = 0; j < task_id; j++) {
            if (results[j].accepted) {
				int32_t pj = params[j]->period_ms;        // period of higher-priority task j
                int32_t ej = params[j]->execution_time_ms; // execution time of task j
                int32_t njobs = (t + pj - 1) / pj;//ceil(t / pj)
				demand += njobs * ej; 
            }
        }

        /* Feasibility check */
        if (demand <= t) {
            accepted = true;
            t_next = t;
            break;
        }
    }

    if (!accepted){
        t_next = -1;//If TDA fails, -1 will be displayed.
	}

	results[task_id].accepted = accepted;
	results[task_id].info.tda_result = t_next;

	printf("Time Demand Analysis (Task %d): %d ms (%s)\n", task_id + 1, t_next,
	       accepted ? "accepted" : "rejected");
}

/* Determine if params[task_id] can be scheduled.
 * - params: array of all task parameters (e.g., needed to perform TDA)
 * - task_id: index such that params[task_id] is the task under consideration
 * - results: output parameter yielding the acceptance test result */
void acceptance_test(struct task_params **params, unsigned int task_id,
		     AcceptanceTestResult results[])
{
	/*--------------------------------------------------------------------
	 * TODO 4: Call the above acceptance tests in a suitable order.
	 *  In particular, recall which of these tests are necessary,
	 *  sufficient, or both.
	 *  Ensure that the final value of result->accepted is true if and
	 *  only if the task encoded by params[task_id] can be scheduled.
	 ---------------------------------------------------------------------*/
	// 1. UTILIZATION BOUND TEST — sufficient acceptance
	utilization_bound_test(params, task_id, results);
	if (results[task_id].accepted)
		return;
	// 2. WORST CASE SIMULATION - Sufficient acceptance
	worst_case_simulation(params, task_id, results);
	if (results[task_id].accepted)
		return;
	// 3. TIME DEMAND ANALYSIS - Sufficient and Necessary 
	time_demand_analysis(params, task_id, results);
}
