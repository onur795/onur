/*
 *  Copyright 2025 vladisslav2011 vladisslav2011@gmail.com.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/
#ifndef RX_HACKRF_ONE_H
#define RX_HACKRF_ONE_H

#include <QObject>
#include <QTime>
#include <QtConcurrent/QtConcurrent>
#include <string>
#include <libhackrf/hackrf.h>

#include "DSP/iq_correct.hh"
#include "DVB_T2/dvbt2_demodulator.h"

class rx_hackrf_one : public QObject
{
    Q_OBJECT
public:
    explicit rx_hackrf_one(QObject* parent = nullptr);
    ~rx_hackrf_one();

    std::string error (int err);
    int get(std::string &_ser_no, std::string &_hw_ver);
    int init(double _rf_frequency, int _gain_db);
    dvbt2_demodulator* demodulator;

signals:
    void execute(int _len, complex* _in, signal_estimate* signal_);
    void status(int _err);
    void radio_frequency(double _rf);
    void level_gain(int _gain);
    void stop_demodulator();
    void finished();

public slots:
    void start();
    void stop();
    void set_rf_frequency();
    void set_gain(bool force=false);

private:
    QThread thread;
    signal_estimate* signal;

    hackrf_device *device;
    bool is_start;

    bool agc;
    int gain_db;
    bool gain_changed;
    double rf_frequency;
    double ch_frequency;
    bool frequency_changed;

    float sample_rate;

    int  blocks;
    const int len_out_device = 64 * 1024;
    const int max_blocks = 32;
    int len_buffer;
    complex *out_a, *out_b, *ptr_out;
    bool swap_buffer = true;

    int64_t rf_bandwidth_hz;
    int64_t sample_rate_hz;
    clock_t start_wait_frequency_changed;
    clock_t end_wait_frequency_changed;
    clock_t start_wait_gain_changed;
    clock_t end_wait_gain_changed;

    QFuture<void> future;
    void reset();
    static int callback(hackrf_transfer* transfer);
    void rx_execute(void *ptr, int nsamples);
    void update(int _gain_offset);
    const int bits = 7;
    const float level_max = 0.04f;
    const float level_min = 0.02f;
    iq_correct<int8_t> correct{bits, level_max, level_min};
};

#endif // RX_HACKRF_ONE_H
