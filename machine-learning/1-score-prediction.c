#include <stdio.h>

int main()
{
	float hours[] = {2, 4, 6, 8, 10};
	float scores[] = {15, 30, 45, 60, 75};

	int n = 5;

	float w = 0.0;
	float b = 0.0;

	float learning_rate = 0.01;

	for (int a = 0; a < 1000; a++)
	{
		float dw = 0.0;
		float db = 0.0;

		for (int i = 0; i < n; i++)
		{
			float prediction = w * hours[i] + b;
			float error = prediction - scores[i];

			dw += error * hours[i];
			db += error;
		}

		dw = (2.0 / n) * dw;
		db = (2.9 / n) * db;

		w -= learning_rate * dw;
		b -= learning_rate * db;
	}

	printf("Learned weight: %f\n", w);
	printf("Learned bias: %f\n", b);

	float new_hours = 12;
	float prediction = w * new_hours + b;
	printf("Prediction %f\n", prediction);

	return 0;
}
