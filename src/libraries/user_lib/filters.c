/*
 * filters.c
 *
 *  Created on: 29 июл. 2020 г.
 *      Author: RevkovMS
 */

#include "libraries/user_lib/filters.h"

/*******************************************************************************
 *
 */
uint32_t calc_sum(uint16_t* arr, uint16_t length)
{
	uint32_t sum = 0;
    int16_t i = length - 1;
    
    if (length == 1)
		return arr[0];
    for (; i >= 0 ; i--)
		sum += arr[i];

	return sum;
}

/*******************************************************************************
 *
 */
void filter_average_init(filter_average_t* filter)
{
	memset(filter->arr, 0, sizeof(filter->arr)/sizeof(filter->arr[0]));
	filter->position = filter->filled_on = 0;
}

/*******************************************************************************
 *
 */
void init_filter_middle(median_filter_of_3_param_t* filter, uint16_t init_val)
{
	uint8_t i = 0;

	for (; i < FILTER_MIDDLE_SIZE; i++)
		filter->arr[i] = init_val;
		
	filter->position = 0;
}

/*******************************************************************************
 *
 */
uint16_t calc_median_filter_of_3(median_filter_of_3_param_t* filter, uint16_t new_val)
{
	uint16_t a = 0;
    uint16_t b = 0; 
    uint16_t c = 0;
	
	filter->arr[filter->position] = new_val;
	filter->position = (uint8_t)((filter->position + 1) % FILTER_MIDDLE_SIZE);

    a = filter->arr[0];
    b = filter->arr[1];
    c = filter->arr[2];
    
	if ((a <= b) && (a <= c))
	  return (b <= c) ? b : c;
	else
	{
	  if ((b <= a) && (b <= c))
		  return (a <= c) ? a : c;
	  else
		  return (a <= b) ? a : b;
	}
}

/*******************************************************************************
 *
 */
void init_median_filter(median_filter_param_t* filter, uint16_t init_val)
{
    filter->position = 0;
    
    memset(filter->arr, init_val, MEDIAN_FILTER_SIZE);
}

/*******************************************************************************
 *
 */
uint16_t calc_median_filter(median_filter_param_t* filter, uint16_t new_val) 
{
	filter->arr[filter->position] = new_val;
	filter->position = (uint8_t)((filter->position + 1) % MEDIAN_FILTER_SIZE);
    
    // Сортировка вставкамиМАКСИМ ДУРАШКА
    for (uint16_t i = 1; i < MEDIAN_FILTER_SIZE; i++) 
    {
        uint16_t key = filter->arr[i];
        int16_t j = i - 1;
        
        // Перемещаем элементы, которые больше ключа, на одну позицию вперед
        while (j >= 0 && filter->arr[j] > key) 
        {
            filter->arr[j + 1] = filter->arr[j];
            j--;
        }
        
        filter->arr[j + 1] = key;
    }
    
    return filter->arr[(MEDIAN_FILTER_SIZE - 1) >> 1];
}

/*******************************************************************************
 *
 */
void add_to_the_moving_average(filter_average_t *filter, uint16_t new_val)
{
	filter->arr[filter->position] = new_val;
	filter->position = (uint8_t)((filter->position + 1) % FILTER_AVERAGE_SIZE);
	if (filter->filled_on < FILTER_AVERAGE_SIZE)
		filter->filled_on++;
}

/*******************************************************************************
 *
 */
uint16_t calc_moving_average(filter_average_t *filter)
{
    uint32_t sum = calc_sum(filter->arr, filter->filled_on);
	return (uint16_t)(sum / filter->filled_on);
}

/*******************************************************************************
 *
 */
uint16_t calc_average(filter_average_t *filter)
{
    uint8_t filled_on = filter->filled_on;
	uint32_t sum = calc_sum(filter->arr, filled_on);
	return (uint16_t)(sum / filled_on);
}

/*******************************************************************************
 *
 */
uint16_t calc_avg(uint16_t *arr, uint8_t length)
{
	uint32_t sum = calc_sum(arr, length);
	return (uint16_t)(sum / length);
}

/*******************************************************************************
 * Расчет линейного уравнения по двум точкам.
 */
int32_t calc_linear_equation(linear_equation_t *linear_equation, int32_t val)
{
    int32_t x1 = linear_equation->x1;
    int32_t x2 = linear_equation->x2;
    int32_t y1 = linear_equation->y1;
    int32_t y2 = linear_equation->y2;

    return (int32_t)((-val * (x2 - x1) - (x1 * y2 - x2 * y1)) / (y1 - y2));
}

void middle_arif_init(middle_arif_param_t *param)
{
	param->count = 0;
    param->index = 0;
    param->avg = 0;
}

// бегущее среднее арифметическое
void middle_arif_add(middle_arif_param_t *param, uint16_t val) 
{
    if (param->index >= MIDDLE_ARIFM_NUM_OF_ELEMENTS) 
        param->index = 0;
    
    param->avg -= param->buf[param->index];
    param->avg += val;
    param->buf[param->index] = val;
    param->index++;

	if (param->count < MIDDLE_ARIFM_NUM_OF_ELEMENTS)
		param->count++;
}

uint16_t middle_arif_calc(middle_arif_param_t *param) 
{
	if (param->count == 0)
		return 0;

	if (param->count < MIDDLE_ARIFM_NUM_OF_ELEMENTS)
		return ((uint16_t)param->avg / param->count); 
	else
		return ((uint16_t)param->avg >> MIDDLE_ARIFM_POWER);
}

void init_exp_run_avg(exp_run_avg_param_t *param, uint16_t init_val, double k)
{
    param->fil_val = (double)init_val;
    param->k = k;
}

uint16_t calc_exp_run_avg(exp_run_avg_param_t *param, uint16_t val)
{
    param->fil_val += ((double)val - param->fil_val) * param->k;
    
    return (uint16_t)(param->fil_val);
}

// бегущее среднее
uint16_t get_exp_run_avg(exp_run_avg_param_t *param)
{
    return (uint16_t)(param->fil_val);
}
