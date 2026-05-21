export interface Snapshot {
  cpu: {
    totalUsage: number
  }

  memory: {
    used: number
    total: number
  }

  network: {
    rx: number
    tx: number
  }

  processes: ProcessInfo[]
}

export interface ProcessInfo {
  pid: number
  name: string
}
