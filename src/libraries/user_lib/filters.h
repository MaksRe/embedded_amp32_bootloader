/*
 * filters.h
 *
 *  Created on: 29 июл. 2020 г.
 *      Author: RevkovMS
 */

#ifndef FILTERS_H_
#define FILTERS_H_

	#include "drivers/mcu.h"
    #include "string.h"
    
    typedef int16_t type_x;
    typedef int16_t type_y;
    
    #define FILTER_MIDDLE_SIZE              (3) // Фиксированная длина, иначе необходимо перерабатывать алгоритм
    #define MEDIAN_FILTER_SIZE              (9)
    #define FILTER_AVERAGE_SIZE             (32)

    #define MIDDLE_ARIFM_POWER              (3)
    #define MIDDLE_ARIFM_NUM_OF_ELEMENTS    ((uint8_t)1 << MIDDLE_ARIFM_POWER)

    typedef struct {
        type_x x1, x2;
        type_y y1, y2;
    } linear_equation_t;

	/* Параметры для медианного фильтра */
	typedef struct {
		uint16_t arr[FILTER_MIDDLE_SIZE];
		uint8_t position; /* Внутренний указатель на элементы массива */
	} median_filter_of_3_param_t;

	/* Параметры для медианного фильтра */
	typedef struct {
		uint16_t arr[MEDIAN_FILTER_SIZE];
		uint8_t position; /* Внутренний указатель на элементы массива */
	} median_filter_param_t;
    
	/* Параметры для фильтра скользящего среднего */
	typedef struct {
		uint16_t arr[FILTER_AVERAGE_SIZE];
		uint8_t position; /* Внутренний указатель на элементы массива */
		uint8_t filled_on; /* На сколько заполнен массив arr актуальными значениями */
	} filter_average_t;

    typedef struct {
        uint8_t index;
        uint8_t count;
        uint16_t buf[MIDDLE_ARIFM_NUM_OF_ELEMENTS];
        uint16_t avg;
    } middle_arif_param_t;

    typedef struct {
        double fil_val;
        double k; // коэффициент фильтрации, 0.01-1.00
    } exp_run_avg_param_t;

    void middle_arif_init(middle_arif_param_t *param);
    // бегущее среднее арифметическое
    void middle_arif_add(middle_arif_param_t *param, uint16_t val);
    uint16_t middle_arif_calc(middle_arif_param_t *param);

    // Расчет суммы
	uint32_t calc_sum(uint16_t* arr, uint16_t length);
    
    // Медианный фильтр
	void init_filter_middle(median_filter_of_3_param_t* filter, uint16_t init_val);
	uint16_t calc_middle_of_3(median_filter_of_3_param_t* filter, uint16_t new_val);
    
    // Расчет скользящего среднего
	void filter_average_init(filter_average_t* filter);
	void add_to_the_moving_average(filter_average_t *filter, uint16_t new_val);
	uint16_t calc_moving_average(filter_average_t *filter);
    
    // Общее среднее
	uint16_t calc_average(filter_average_t *filter);
	uint16_t calc_avg(uint16_t *arr, uint8_t length);
    
    // Расчет линейного уравнения
    // нахождение X по точкам [x1;x2][y1;y2]
    // val - значение Y
    int32_t calc_linear_equation(linear_equation_t *linear_equation, int32_t val);

    // бегущее среднее
    void init_exp_run_avg(exp_run_avg_param_t *param, uint16_t init_val, double k);
    uint16_t get_exp_run_avg(exp_run_avg_param_t *param);
    uint16_t calc_exp_run_avg(exp_run_avg_param_t *param, uint16_t val);

    void init_median_filter(median_filter_param_t* filter, uint16_t init_val);
    uint16_t calc_median_filter(median_filter_param_t* filter, uint16_t new_val);
    
#endif /* FILTERS_H_ */
