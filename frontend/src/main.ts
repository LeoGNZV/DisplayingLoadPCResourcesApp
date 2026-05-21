import './styles.css'

import { cpuChart } from './charts'
import { Snapshot } from './types'
import { socket } from './websocket'

const cpuValue = document.getElementById('cpu-value')!
const memoryValue = document.getElementById('memory-value')!
const networkValue = document.getElementById('network-value')!
const processTable = document.getElementById('process-table')!

socket.onmessage = (event) => {
  const data: Snapshot = JSON.parse(event.data)

  cpuValue.textContent = `${data.cpu.totalUsage.toFixed(2)} %`

  memoryValue.textContent = `${data.memory.used} / ${data.memory.total} MB`

  networkValue.textContent = `RX ${data.network.rx} KB | TX ${data.network.tx} KB`

  cpuChart.data.labels?.push('')

  cpuChart.data.datasets[0].data.push(data.cpu.totalUsage)

  if (cpuChart.data.labels!.length > 30) {
    cpuChart.data.labels!.shift()
    cpuChart.data.datasets[0].data.shift()
  }

  cpuChart.update('active')

  processTable.innerHTML = ''

  data.processes.forEach((process) => {
    const row = document.createElement('tr')

    row.innerHTML = `
      <td>${process.pid}</td>
      <td>${process.name}</td>
    `

    processTable.appendChild(row)
  })
}
