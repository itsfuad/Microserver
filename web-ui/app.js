// JavaScript for the web UI
document.addEventListener('DOMContentLoaded', function() {
    loadJobs();
    loadLogs();
    loadMonitoringData();

    document.getElementById('job-form').addEventListener('submit', function(e) {
        e.preventDefault();
        addJob();
    });
});

function loadJobs() {
    fetch('/api/jobs')
        .then(response => response.json())
        .then(jobs => {
            const jobList = document.getElementById('job-list');
            jobList.innerHTML = '';
            jobs.forEach(job => {
                const li = document.createElement('li');
                li.textContent = `${job.method} ${job.url} - ${job.cronExpression}`;
                jobList.appendChild(li);
            });
        })
        .catch(error => console.error('Error loading jobs:', error));
}

function addJob() {
    const url = document.getElementById('url').value;
    const method = document.getElementById('method').value;
    const cron = document.getElementById('cron').value;
    const retries = document.getElementById('retries').value;

    const job = { url, method, cronExpression: cron, retries: parseInt(retries) };

    fetch('/api/jobs', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(job)
    })
    .then(response => {
        if (response.ok) {
            loadJobs();
            document.getElementById('job-form').reset();
        }
    })
    .catch(error => console.error('Error adding job:', error));
}

function loadLogs() {
    fetch('/api/logs')
        .then(response => response.text())
        .then(logs => {
            document.getElementById('log-content').textContent = logs;
        })
        .catch(error => console.error('Error loading logs:', error));
}

function loadMonitoringData() {
    fetch('/api/monitoring')
        .then(response => response.json())
        .then(data => {
            document.getElementById('temperature').textContent = data.temperature;
            document.getElementById('battery').textContent = data.batteryVoltage;
        })
        .catch(error => console.error('Error loading monitoring data:', error));
}

// Refresh monitoring data every 5 seconds
setInterval(loadMonitoringData, 5000);
