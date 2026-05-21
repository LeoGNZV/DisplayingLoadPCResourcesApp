import Chart from 'chart.js/auto'

export const cpuChart = new Chart(
  document.getElementById('cpuChart') as HTMLCanvasElement,
  {
    type: 'line',
    data: {
      labels: [],
      datasets: [
        {
          label: 'CPU %',
          data: []
        }
      ]
    }
  }
)
